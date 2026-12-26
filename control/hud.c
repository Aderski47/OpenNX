// OpenNX Cinema. Local X11 display client, little-endian Linux.
#include <stdint.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <poll.h>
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

 while(len){
#ifdef TEST_PIPE
 struct pollfd check={fd,POLLIN,0};
 if(poll(&check,1,600)<=0)exit(4);
#endif
 int k=read(fd,p,len);if(k<=0)exit(4);p=(char*)p+k;len-=k;}

}
static U word(unsigned char *p){U a;memcpy(&a,p,4);return a;}
static int half(unsigned char *p){return p[0]+256*p[1];}
static int setup(void){
#ifdef TEST_PIPE
 fd=0;out=1;
#else
 struct sockaddr_un addr={.sun_family=AF_UNIX,.sun_path="/tmp/.X11-unix/X0"};
 struct timeval stall={.tv_sec=2};
 // One process. Only wait for connection readiness, never relaunch a failed UI.
 for(int tries=0;tries<=100;tries++){
  fd=out=socket(AF_UNIX,SOCK_STREAM,0);
  if(fd<0||setsockopt(fd,SOL_SOCKET,SO_SNDTIMEO,&stall,sizeof stall)||
     setsockopt(fd,SOL_SOCKET,SO_RCVTIMEO,&stall,sizeof stall))return 1;
  if(!connect(fd,(void*)&addr,sizeof(addr))){printf("Display ready after %d polls\n",tries);break;}
  int err=errno;close(fd);
  if(tries==100||(err!=ENOENT&&err!=ECONNREFUSED)){printf("display errno=%d\n",err);return 1;}
  usleep(100000);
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
 if(!s[20]||s[22]!=0||off+8*s[21]+40>size||limit<512||
    (word(s+8)&63)!=63||(base&63))return 2;
 unsigned char *r=s+off+8*s[21];
 if(half(r+20)!=480||half(r+22)!=800)return 2;
 root=word(r);depth=r[38];
 for(int i=0;i<s[21];i++)if(s[off+i*8]==depth&&s[off+i*8+2]==32)bpp=s[off+i*8+1];
 if(!((depth==24&&bpp==32)||(depth==16&&bpp==16)))return 2;
 U req[]={55|(4<<16),gc,root,0};sendall(req,sizeof req);return depth==24?0:2;
}
static void paint(Rect a,int glass){
 static uint16_t buf[8192];
 int stride=((a.h*bpp+31)/32)*4;
 int count=(limit>4096?4096:limit)-6;
 for(int start=0;start<a.w;){
  int rows=count*4/stride;
  if(rows<=0)exit(3);
  if(rows>a.w-start)rows=a.w-start;
  int bytes=stride*rows;
  U req[]={72|(2<<8)|((6+bytes/4)<<16),a.id,gc,a.h|(rows<<16),start<<16,depth<<8};
  sendall(req,sizeof req);
  memset(buf,0,bytes);
  for(int i=0;i<rows;i++)for(int j=0;j<a.h;j++){
   U c=px[a.y+a.h-1-j][a.x+start+i];
   int k=(stride/2)*i+j*(bpp/16);
   // Zero alpha outside the glyph. A one-pixel keyline keeps it legible over highlights.
   unsigned alpha=255;
   if(glass&&!c){
    alpha=0;
    int x=a.x+start+i,y=a.y+a.h-1-j;
    for(int dy=-1;dy<=1;dy++)for(int dx=-1;dx<=1;dx++)
     if(x+dx>=a.x&&x+dx<a.x+a.w&&y+dy>=a.y&&y+dy<a.y+a.h&&px[y+dy][x+dx])alpha=240;
   }
   buf[k]=c;buf[k+1]=(c>>16)|(alpha<<8);
  }
  sendall(buf,bytes);start+=rows;
 }
}
#include <time.h>
#include <signal.h>
#ifdef TEST_PIPE

#define printf(...) fprintf(stderr,__VA_ARGS__)
#define puts(s) fprintf(stderr,"%s\n",s)
#define TICK 100
#else

#define TICK 2000
#endif
static long long now(void){
 struct timespec t; clock_gettime(CLOCK_MONOTONIC,&t);
 return 1000LL*t.tv_sec+t.tv_nsec/1000000;
}
static long long start;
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
static int ratio=2,grid,cross,wide,menu,clean,done;
static const char *names[]={"16:9","1.85","2.35","2.39","9:16"};
static int num[]={16,185,235,239,9},den[]={9,100,100,100,16};
enum {BADGE=8, CHIP, PANEL, N};
static Rect w[N];
static int mapped[N];
static long long deadline;
static void create(int k,int x,int y,int width,int h,U color){
 U id=base+2+k;
 w[k]=(Rect){x,y,width,h,id};
 U events=(1<<16)|(1<<17);
 if(k>=BADGE)events|=1<<15;
 if(k>=CHIP)events|=(1<<2)|(1<<3);
 U req[]={1|(11<<16),id,root,(480-y-h)|(x<<16),h|(width<<16),1<<16,0,
          (1<<1)|(1<<9)|(1<<11),k>=CHIP?0:0xff000000|color,1,events};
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
#include "daily.h"
static void draw(int k){
 if(!mapped[k])return;
 Rect a=w[k];
 box(a.x,a.y,a.w,a.h,0);
 edge(k==PANEL);
 paint(a,1);
}
static void layout(void){
 int width=wide?800:720,x=(800-width)/2;
 int r=guides&&ratio!=4?ratio:0;
 int h=2*((width*den[r]+num[r])/(2*num[r])),y=(480-h)/2;
 if(guides&&ratio==4){
  width=2*((h*9+16)/32);x=(800-width)/2;
  place(0,x-2,y,2,h,!clean);place(1,x+width,y,2,h,!clean);
 }else{
  place(0,x,y-2,width,2,guides&&!clean);place(1,x,y+h,width,2,guides&&!clean);
 }
 for(int i=1;i<=2;i++){
  place(i+1,x+width*i/3,y,1,h,grid&&!clean);
  place(i+3,x,y+h*i/3,width,1,grid&&!clean);
 }
 place(6,388,239,24,2,cross&&!clean);place(7,399,228,2,24,cross&&!clean);
 show(CHIP,!clean);show(PANEL,!clean);
 for(int i=BADGE;i<N;i++)draw(i);
 printf("%lldms frame=%s width=%d height=%d grid=%d center=%d menu=%d clean=%d\n",
        now()-start,names[ratio],width,h,grid,cross,menu,clean);
}
static void tap(unsigned char *r){
 U id=word(r+12);
 if(r[1]!=1||clean)return;
 if(id!=w[CHIP].id&&id!=w[PANEL].id)return;
 int x=half(r+26),y=H-1-half(r+24);
 if(x>=W||y<0||y>=H)return;
 int side=id==w[PANEL].id;
 printf("%lldms tap page=%d edge=%d row=%d x=%d y=%d\n",now()-start,page,side,y/STEP,x,y);
 action(side,y/STEP);
 printf("state page=%d exit=%d\n",page,done);
 if(done)return;
 layout();
}
int main(void){
 #ifdef TEST_PIPE
 alarm(8);
#else
 alarm(195);
#endif
 setbuf(stdout,NULL);
 puts("ARM running, connecting display");
 clearReadings();
 long long begin=now();
 int rc=init();printf("display rc=%d depth=%d bpp=%d requestLimit=%d\n",rc,depth,bpp,limit);if(rc)return rc;
 for(int i=0;i<8;i++)create(i,0,0,2,2,i<2||i>=6?amber:muted);
 create(BADGE,298,6,204,34,dark);
 create(CHIP,0,Y,W,H,0);
 create(PANEL,800-W,Y,W,H,0);
 U sync[]={43|(1<<16)};sendall(sync,sizeof sync);unsigned char r[32];
 if(!reply(r))return 8;puts("windows ready");
 start=now();layout();printf("Edge icons mapped request at %lldms\n",now()-begin);
 long long next=start,end=start+90*TICK,readAt=start+TICK;
 int events=0;
 while(!done&&now()<end&&events<4096){
  if((menu||clean)&&now()>=deadline){menu=clean=page=0;printf("idle return\n");layout();}
  if(readAt&&now()>=readAt){
   readAt=0;if(!menu&&!clean){refresh();draw(CHIP);}
  }
  if(now()>=next){
   printf("%lldms heartbeat events=%d menu=%d page=%d\n",now()-start,events,menu,page);
   next=now()+5*TICK;
  }
  long long until=next<end?next:end;
  if(readAt&&readAt<until)until=readAt;
  if((menu||clean)&&deadline<until)until=deadline;
  int wait=until-now();if(wait<=0)continue;
  struct pollfd p={fd,POLLIN,0};int n=poll(&p,1,wait);
  if(!n)continue;
  if(n<0||!(p.revents&POLLIN))return 6;
  receive(r,32);events++;
  int type=r[0]&127;
  if(!type){printf("X error=%u request=%u\n",r[1],r[10]);return 5;}
  if(type==15)printf("%lldms window=%u visibility=%u\n",now()-start,word(r+4)-base-2,r[8]);
  if(type==17){puts("window destroyed");return 9;}
  if(type==19||type==18)printf("%lldms mapped=%d window=%u\n",now()-start,type==19,word(r+8)-base-2);
  if(type==4){readAt=0;tap(r);}
  if(type==5)printf("%lldms released window=%u\n",now()-start,word(r+12)-base-2);
  if(type==12&&!half(r+16))printf("%lldms expose window=%u\n",now()-start,word(r+4)-base-2);
  if(type==12&&!half(r+16))for(int i=BADGE;i<N;i++)if(word(r+4)==w[i].id)draw(i);
 }
 printf("Closed events=%d elapsed=%lldms exitTapped=%d\n",events,now()-start,done);
 return 0;
}
