#include <errno.h>
// OpenNX Cinema. Local X11 display client, little-endian Linux.
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include "font.h"
typedef uint32_t U;
enum {white=0xf6f7fb, amber=0xffb348, muted=0xb1bac7, dark=0x101216, tile=0x21252c};
static U px[480][800];
static void box(int x,int y,int w,int h,U c){
 for(int j=y;j<y+h;j++)for(int i=x;i<x+w;i++)px[j][i]=c;
}
static void label(int x,int y,int s,U c,const char *t){
 for(;*t;t++){
  const unsigned char *a=font[s][*t-32];
  for(int j=0;j<32&&y+j<480;j++)for(int i=0;i<32&&x+i<800;i++){
   int v=a[1+j*32+i];
   if(!v)continue;
   U d=px[y+j][x+i],out=0;
   for(int k=0;k<24;k+=8)out|=((((c>>k)&255)*v+((d>>k)&255)*(255-v))/255)<<k;
   px[y+j][x+i]=out;
  }
  x+=*a;
 }
}
typedef struct {int x,y,w,h;U id;} Rect;
static int fd,out,depth,bpp,limit;
static U root,base,gc;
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
 for(int tries=0;tries<51;tries++){
  fd=out=socket(AF_UNIX,SOCK_STREAM,0);
  if(fd<0)return 1;
  if(!connect(fd,(void*)&addr,sizeof addr))break;
  close(fd);if(tries==50)return 1;
  usleep(200000);
 }
#endif
 uint16_t hello[6]={'l',11};
 sendall(hello,12);
 unsigned char h[8],s[65536];receive(h,8);
 int size=4*half(h+6);
 if(h[0]!=1||size<32||size>65536)return 2;
 receive(s,size);
 base=word(s+4);gc=base+1;limit=half(s+18);
 int off=32+((half(s+16)+3)&~3);
 if(!s[20]||s[22]!=0||off+8*s[21]+40>size||limit<500||
    (word(s+8)&63)!=63||(base&63))return 2;
 unsigned char *r=s+off+8*s[21];
 if(half(r+20)!=480||half(r+22)!=800)return 2;
 root=word(r);depth=r[38];
 for(int i=0;i<s[21];i++)if(s[off+i*8]==depth&&s[off+i*8+2]==32)bpp=s[off+i*8+1];
 if(!((depth==24&&bpp==32)||(depth==16&&bpp==16)))return 2;
 U req[]={55|(4<<16),gc,root,0};sendall(req,sizeof req);return depth==24?0:2;
}
static void paint(Rect a){
 static uint16_t buf[8192];
 int stride=((a.h*bpp+31)/32)*4;
 int count=(limit>4096?4096:limit)-6;
 for(int start=0;start<a.w;){
  int rows=count*4/stride;
  if(rows>a.w-start)rows=a.w-start;
  int bytes=stride*rows;
  U req[]={72|(2<<8)|((6+bytes/4)<<16),a.id,gc,a.h|(rows<<16),start<<16,depth<<8};
  sendall(req,sizeof req);
  memset(buf,0,bytes);
  for(int i=0;i<rows;i++)for(int j=0;j<a.h;j++){
   U c=px[a.y+a.h-1-j][a.x+start+i];
   int k=(stride/2)*i+j*(bpp/16);
   if(bpp==32){buf[k]=c;buf[k+1]=(c>>16)|0xff00; // NX2000 OSD opaque high byte
}
   else buf[k]=((c>>8)&0xf800)|((c>>5)&0x7e0)|((c>>3)&31);
  }
  sendall(buf,bytes);start+=rows;
 }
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
static long long first=-1,lastWrite=-1;
static int samples;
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
  if(*name && size>0 && !strcmp(last,name) && size>old){
   if(lastWrite<0 || now()-lastWrite>2*TICK+TICK/2)first=now();
   lastWrite=now();
  }else{
   first=lastWrite=-1;
   if(samples && size>0 && *name)first=lastWrite=now();
  }
  old=size;strcpy(last,name);
 }
 samples++;
}
static int reply(unsigned char *r){
 receive(r,32);
 if(r[0]!=1||word(r+4)){printf("X request failed kind=%u detail=%u\n",r[0],r[1]);return 0;}
 return 1;
}
static U shape;
static int init(void){
 int rc=setup();if(rc){printf("Setup failed %d\n",rc);return rc;}
 unsigned char r[32];
 U ask[]={98|(4<<16),5,0x50414853,0x45};
 sendall(ask,sizeof ask);
 if(!reply(r)||!r[8]){puts("No SHAPE. No guides mapped.");return 7;}
 shape=r[9];
 U version[]={shape|(1<<16)};
 sendall(version,sizeof version);
 if(!reply(r))return 7;
 printf("SHAPE %d.%d\n",half(r+8),half(r+10));
 if(half(r+8)<1||(half(r+8)==1&&!half(r+10)))return 7;
 return 0;
}
#ifdef TEST_PIPE
#define DIR19 ""
#else
#define DIR19 "/mnt/mmc/OPENNX/"
#endif
static int guides,ratio=2,grid,cross,wide,menu,clean,writing,done;
static const char *names[]={"16:9","1.85","2.35","2.39"};
static int num[]={16,185,235,239},den[]={9,100,100,100};
enum {BADGE=8, CHIP, PANEL, N};
static Rect w[N];
static int mapped[N];
static long long deadline;
static const char *note;
static void load(void){
 FILE *f=fopen(DIR19 "HUD.TXT","r");
 if(!f)return;
 char buf[16];
 if(fgets(buf,sizeof buf,f)&&strlen(buf)>=4&&buf[0]>='0'&&buf[0]<='3'&&strspn(buf+1,"01")>=3){
  ratio=buf[0]-48; grid=buf[1]-48; cross=buf[2]-48; wide=buf[3]-48;guides=buf[4]!='0';
 }
 fclose(f);
}
static int save(void){
 FILE *f=fopen(DIR19 "HUD.NEW","w");
 if(!f)return 0;
 int ok=fprintf(f,"%d%d%d%d%d\n",ratio,grid,cross,wide,guides)==6;
 if(fclose(f)||!ok)return 0;
 return !rename(DIR19 "HUD.NEW",DIR19 "HUD.TXT");
}
static void create(int k,int x,int y,int width,int h,U color){
 U id=base+2+k;
 w[k]=(Rect){x,y,width,h,id};
 U events=(1<<16)|(1<<17);
 if(k>=BADGE)events|=1<<15;
 if(k>=CHIP)events|=(1<<2)|(1<<3);
 U req[]={1|(11<<16),id,root,(480-y-h)|(x<<16),h|(width<<16),1<<16,0,
          (1<<1)|(1<<9)|(1<<11),0xff000000|color,1,events};
 sendall(req,sizeof req);
 if(k<CHIP){
  U empty[]={shape|(1<<8)|(4<<16),2<<8,id,0};
  sendall(empty,sizeof empty);
 }
}
static void show(int k,int on){
 if(mapped[k]==on)return;
 mapped[k]=on;
 U req[]={(on?8:10)|(2<<16),w[k].id};sendall(req,sizeof req);
}
static void place(int k,int x,int y,int width,int h,int visible){
 Rect a=w[k];
 if(visible&&(x!=a.x||y!=a.y||width!=a.w||h!=a.h)){
  U req[]={12|(7<<16),a.id,15,480-y-h,x,h,width};sendall(req,sizeof req);
  w[k]=(Rect){x,y,width,h,a.id};
 }
 show(k,visible);
}
#include "media.h"
#include "blend.h"
#include "home.h"
#include "cinema.h"
static void draw(int k){
 if(!mapped[k])return;
 Rect a=w[k];
 box(a.x,a.y,a.w,a.h,dark);
 if(k==PANEL){
  panel();
 }else if(k==CHIP){
  box(a.x,a.y,3,a.h,amber);label(a.x+11,a.y+10,1,amber,"NX");
 }else if(k==BADGE){
  char text[40];long long sec=(now()-first)/1000;
  snprintf(text,sizeof text,"MP4 WRITE  ~%02lld:%02lld",sec/60,sec%60);
  label(a.x+8,a.y+6,1,amber,text);
 }
 paint(a);
}
static void layout(void){
 int width=wide?800:720,x=(800-width)/2;
 int h=2*((width*den[ratio]+num[ratio])/(2*num[ratio])),y=(480-h)/2;
 place(0,x,y-2,width,2,guides&&!clean);place(1,x,y+h,width,2,guides&&!clean);
 for(int i=1;i<=2;i++){
  place(i+1,x+width*i/3,y,1,h,grid&&!clean);
  place(i+3,x,y+h*i/3,width,1,grid&&!clean);
 }
 place(6,388,239,24,2,cross&&!clean);place(7,399,228,2,24,cross&&!clean);
 show(BADGE,writing&&!clean);show(CHIP,!menu&&!clean&&!writing);show(PANEL,menu);
 for(int i=BADGE;i<N;i++)draw(i);
 printf("%lldms frame=%s width=%d height=%d grid=%d center=%d menu=%d clean=%d\n",
        now()-start,names[ratio],width,h,grid,cross,menu,clean);
}
static void tap(unsigned char *r){
 U id=word(r+12);
 if(r[1]!=1||clean)return;
 note=NULL;deadline=now()+10*TICK;
 if(id==w[CHIP].id&&!menu)toggle();
 else if(id==w[PANEL].id&&menu){
  int x=half(r+26),y=479-half(r+24);
  for(int j=0;j<count;j++){
   Hit h=hits[j];
   if(x>=h.x&&x<h.x+h.w&&y>=h.y&&y<h.y+h.h){action(h.id);break;}
  }
 }else return;
 layout();
}
int main(void){
 alarm(920);setbuf(stdout,NULL);clearReadings();load();
 long long boot=now();int rc=init();if(rc)return rc;
 for(int i=0;i<8;i++)create(i,0,0,2,2,i<2||i>=6?amber:muted);
 create(BADGE,298,6,204,34,dark);
 create(CHIP,8,205,52,44,dark);
 create(PANEL,0,0,800,480,dark);
 U sync[]={43|(1<<16)};sendall(sync,sizeof sync);unsigned char r[32];
 if(!reply(r))return 8;bindHome();
 start=now();menu=pending=1;deadline=start+10*TICK;layout();
#ifndef TEST_PIPE
 FILE *status=fopen(DIR19 "A19RUN.TXT","a");
 if(status){fprintf(status,"Dashboard sent. HOME mapping=%d\n",home);fclose(status);}
#endif
 printf("Home sent %lldms after process start\n",now()-boot);
 long long next=start,end=start+450*TICK;
 int events=0;
 while(!done&&now()<end&&events<4096){
  if((menu||clean)&&now()>=deadline){resetPage();menu=clean=0;layout();}
  if(now()>=next){
   movie();next=now()+TICK;
   int active=lastWrite>=0&&now()-lastWrite<2*TICK;
   if(active!=writing){
    if(active&&menu){resetPage();menu=0;layout();}
    writing=active;printf("%lldms writeBadge=%d\n",now()-start,writing);
    show(BADGE,writing&&!clean);show(CHIP,!menu&&!clean&&!writing);if(!writing)draw(CHIP);
   }
   if(writing)draw(BADGE);
  }
  if(menu&&pending){
   pending=0;
   if(!recent())refresh();
   if(now()<deadline)draw(PANEL);
  }
  long long until=next<end?next:end;
  if((menu||clean)&&deadline<until)until=deadline;
  int wait=until-now();if(wait<=0)continue;
  struct pollfd p={fd,POLLIN,0};int n=poll(&p,1,wait);
  if(!n)continue;
  if(n<0||!(p.revents&POLLIN))return 6;
  receive(r,32);events++;
  int type=r[0]&127;
  if(!type){printf("X error=%u request=%u\n",r[1],r[10]);return 5;}
  if(type==15)printf("%lldms window=%u visibility=%u\n",now()-start,word(r+4)-base-2,r[8]);
  if(type==17)return 9;
  if(type==2&&home&&r[1]==225){
   static U last;U stamp=word(r+4);
   if(!last||stamp-last>350){toggle();layout();puts("HOME");}
   last=stamp;
  }
  if(type==4)tap(r);
  if(type==12&&!half(r+16))for(int i=BADGE;i<N;i++)if(word(r+4)==w[i].id)draw(i);
 }
 printf("Closed events=%d elapsed=%lldms exitTapped=%d\n",events,now()-start,done);
 return 0;
}
