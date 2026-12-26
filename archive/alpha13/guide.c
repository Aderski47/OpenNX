// OpenNX Cinema. Local X11 display client, little-endian Linux.
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
typedef uint32_t U;
static int fd,out,depth,bpp,limit;
static U root,base;
static void sendall(const void *p,int len){
 while(len){int k=write(out,p,len);if(k<=0)exit(3);p=(char*)p+k;len-=k;}
}
static void receive(void *p,int len){
 while(len){int k=read(fd,p,len);if(k<=0)exit(4);p=(char*)p+k;len-=k;}
}
static U word(unsigned char *p){U a;memcpy(&a,p,4);return a;}
static int half(unsigned char *p){return p[0]+256*p[1];}
static int setup(void){
#ifdef TEST_PIPE
 fd=0;out=1;
#else
 struct sockaddr_un addr={.sun_family=AF_UNIX,.sun_path="/tmp/.X11-unix/X0"};
 fd=out=socket(AF_UNIX,SOCK_STREAM,0);
 if(fd<0||connect(fd,(void*)&addr,sizeof(addr)))return 1;
#endif
 uint16_t hello[6]={'l',11};
 sendall(hello,12);
 unsigned char h[8],s[65536];receive(h,8);
 int size=4*half(h+6);
 if(h[0]!=1||size<32||size>65536)return 2;
 receive(s,size);
 base=word(s+4);limit=half(s+18);
 int off=32+((half(s+16)+3)&~3);
 if(!s[20]||s[22]!=0||off+8*s[21]+40>size||limit<500||
    (word(s+8)&63)!=63||(base&63))return 2;
 unsigned char *r=s+off+8*s[21];
 if(half(r+20)!=480||half(r+22)!=800)return 2;
 root=word(r);depth=r[38];
 for(int i=0;i<s[21];i++)if(s[off+i*8]==depth&&s[off+i*8+2]==32)bpp=s[off+i*8+1];
 if(!((depth==24&&bpp==32)||(depth==16&&bpp==16)))return 2;
 return depth==24?0:2;
}
#include <poll.h>
#include <time.h>
#include <signal.h>
#include <sys/stat.h>
#include <strings.h>
#include <dirent.h>
#ifdef TEST_PIPE
#define DCIM "DCIM"
#define printf(...) fprintf(stderr,__VA_ARGS__)
#define puts(s) fprintf(stderr,"%s\n",s)
#define TICK 100
#else
#define DCIM "/mnt/mmc/DCIM"
#define TICK 2000
#endif
static long long now(void){
 struct timespec t; clock_gettime(CLOCK_MONOTONIC,&t);
 return 1000LL*t.tv_sec+t.tv_nsec/1000000;
}
static long long start;
static void movie(void){
 // Sample only directory metadata. Bounded for a clean test card.
 static char last[128];static long long old=-1;
 char name[128]=""; long long size=-1;time_t latest=0;
 DIR *d=opendir(DCIM);if(!d)return;
 struct dirent *a,*b;int budget=256;
 while(budget>0&&(a=readdir(d))){
  budget--;
  if(a->d_name[0]=='.'||strlen(a->d_name)>32)continue;
  char sub[80];struct stat st;
  snprintf(sub,sizeof sub,DCIM "/%.32s",a->d_name);
  if(lstat(sub,&st)||!S_ISDIR(st.st_mode))continue;
  DIR *f=opendir(sub);if(!f)continue;
  while(budget>0&&(b=readdir(f))){
   budget--;size_t n=strlen(b->d_name);
   if(n<5||n>40||strcasecmp(b->d_name+n-4,".mp4"))continue;
   char p[128];snprintf(p,sizeof p,"%s/%.40s",sub,b->d_name);
   if(lstat(p,&st)||!S_ISREG(st.st_mode))continue;
   if(st.st_mtime>latest||(st.st_mtime==latest&&strcmp(p,name)>0)){
    strcpy(name,p);latest=st.st_mtime;size=st.st_size;
   }
  }
  closedir(f);
 }
 closedir(d);
 if(old!=size||strcmp(last,name)){
  printf("%lldms MP4 %.40s bytes=%lld\n",now()-start,*name?strrchr(name,'/')+1:"none",size);
  old=size;strcpy(last,name);
 }
}
static int reply(unsigned char *r){
 receive(r,32);
 if(r[0]!=1||word(r+4)){printf("X request failed kind=%u detail=%u\n",r[0],r[1]);return 0;}
 return 1;
}
int main(int argc,char **argv){
 alarm(80);
 int width=argc==2&&!strcmp(argv[1],"800")?800:720;
 int height=2*((width*50+117)/235);
 printf("A13 width=%d clear height=%d\n",width,height);
 int rc=setup();if(rc){printf("Setup failed %d\n",rc);return rc;}
 unsigned char r[32];
 U ask[]={98|(4<<16),5,0x50414853,0x45};
 sendall(ask,sizeof ask);
 if(!reply(r)||!r[8]){puts("No SHAPE. No guides mapped.");return 7;}
 U shape=r[9];
 U version[]={shape|(1<<16)};
 sendall(version,sizeof version);
 if(!reply(r))return 7;
 printf("SHAPE %d.%d\n",half(r+8),half(r+10));
 if(half(r+8)<1||(half(r+8)==1&&!half(r+10)))return 7;
 for(int i=0;i<2;i++){
  U id=base+2+i;
  int x=i?(480+height)/2:(480-height)/2-2;
  U create[]={1|(11<<16),id,root,x|(((800-width)/2)<<16),2|(width<<16),1<<16,0,
              (1<<1)|(1<<9)|(1<<11),0xffffb348,1,(1<<16)|(1<<17)};
  U empty[]={shape|(1<<8)|(4<<16),2<<8,id,0};
  sendall(create,sizeof create);sendall(empty,sizeof empty);
 }
 // Synchronize before mapping. Any shape error closes both windows.
 U sync[]={43|(1<<16)};sendall(sync,sizeof sync);
 if(!reply(r))return 8;
 start=now();
 for(int i=0;i<2;i++){U map[]={8|(2<<16),base+2+i};sendall(map,sizeof map);}
 long long next=start,end=start+30*TICK;
 int events=0;
 while(now()<end&&events<256){
  if(now()>=next){movie();next=now()+TICK;}
  struct pollfd p={fd,POLLIN,0};
  long long wait=(next<end?next:end)-now();
  if(wait<=0)continue;
  int n=poll(&p,1,(int)wait);
  if(!n)continue;
  if(n<0||!(p.revents&POLLIN))return 6;
  receive(r,32);events++;
  int type=r[0]&127;
  if(!type){printf("X error=%u request=%u\n",r[1],r[10]);return 5;}
  if(type==15)printf("%lldms guide=%u visibility=%u\n",now()-start,word(r+4)-base-2,r[8]);
  if(type==19)printf("%lldms mapped=%u\n",now()-start,word(r+8)-base-2);
  if(type==17||type==18){puts("Guide removed, closing");return 0;}
 }
 printf("Closed events=%d elapsed=%lldms\n",events,now()-start);
 return 0;
}
