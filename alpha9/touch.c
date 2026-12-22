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
 fd=out=socket(AF_UNIX,SOCK_STREAM,0);
 if(fd<0||connect(fd,(void*)&addr,sizeof(addr)))return 1;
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
 U req[]={55|(4<<16),gc,root,0};sendall(req,sizeof req);return 0;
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
#include "media.h"
#include "settings.h"
static Rect panel={40,56,720,144,0};
static int hidden,reopens;
static int taps,frames,presses,releases,exposes,ack;
#ifdef TEST_PIPE
static int fakeM=1,fakeSS=91;
#endif
static void refreshValues(void){
 clearReadings();
#ifdef TEST_PIPE
 char rows[64];snprintf(rows,sizeof rows,"[00000010] %02X 00 00 00\n",fakeSS);
 char data[384];
 snprintf(data,sizeof data,"%s[00000040] %02X 00 00 00\n[00000484] %02X 00 00 00\n[00000064] 04 00 00 00\n[00000220] 00 00 00 00\n[00000074] 01 00 00 00\n",rows,3*fakeM,3*fakeM);
 FILE *f=fmemopen(data,strlen(data),"r");
 if(f){preferences(f);fclose(f);}
 strcpy(rate,"24.000 fps");strcpy(sizeText,"1920 x 810");strcpy(clip,"DEMO_001.MP4");
#else
 FILE *f=popen("/usr/bin/prefman dump 1 2>/dev/null","r");
 if(f){preferences(f);if(pclose(f))clearReadings();}
 strcpy(clip,"No MP4");strcpy(sizeText,"--");strcpy(rate,"--");
 scan("/mnt/mmc/DCIM");
#endif
 fprintf(stderr,"Refresh %d mode=%s shutter=%s angle24=%s clip=%s | %s | %s\n",taps,expert,shutter,angle,clip,sizeText,rate);
}
#include "controls.h"
static void render(void){
 int x=panel.x,y=panel.y;
 box(x,y,panel.w,panel.h,dark);
 box(x,y,4,panel.h,amber);
 if(hidden)label(x+24,y+24,2,amber,"Fn");
 else{
  if(page)editor(x,y);
  else{
  box(x+10,y+4,86,62,0x34291c);
  box(x+100,y+4,124,62,0x34291c);
  const char *titles[]={"MODE >","SAVED SS >","ISO","WB","DEG @ 24p"};
  const char *values[]={expert,shutter,iso,wb,angle};
  int offsets[]={18,102,238,350,511};
  for(int i=0;i<5;i++){
   int xx=x+offsets[i];
   label(xx,y+10,0,muted,titles[i]);
   label(xx,y+32,2,i<2?amber:white,values[i]);
  }
  box(x+16,y+70,592,1,0x363b43);
  if(notice)label(x+16,y+96,1,amber,notice);
  else if(!strcmp(iso,"Auto"))label(x+16,y+96,1,amber,"Auto ISO: use fixed ISO to compare");
  else{
  label(x+18,y+80,0,muted,"LAST MP4");
  label(x+18,y+104,0,white,clip);
  label(x+202,y+96,1,white,sizeText);
  label(x+340,y+96,1,white,rate);
  }
  box(x+481,y+79,127,57,0x392c1a);
  label(x+499,y+96,1,amber,"REFRESH");
  }
  box(x+618,y+6,96,63,tile);
  box(x+618,y+75,96,63,tile);
  label(x+641,y+26,1,white,"HIDE");
  label(x+644,y+95,1,white,"EXIT");
 }
 paint(panel);frames++;
 // GetGeometry is a round trip after drawing, without reading screen pixels.
 U query[]={14|(2<<16),panel.id};sendall(query,sizeof query);
}
static long long ms(void){
 struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);
 return t.tv_sec*1000LL+t.tv_nsec/1000000;
}
int main(void){
 signal(SIGPIPE,SIG_IGN);signal(SIGALRM,SIG_DFL);alarm(140);
#ifdef TEST_PIPE
 if(getenv("START_SS"))fakeSS=atoi(getenv("START_SS"));
#endif
 fprintf(stderr,"ARM started\n");
 refreshValues();
 int rc=setup();
 if(rc){fprintf(stderr,"Setup failed %d\n",rc);return rc;}
 panel.id=base+2;
 fprintf(stderr,"A9 alpha=FF (32bpp) depth=%d bpp=%d\n",depth,bpp);
 // Subscribe to this window only. No keys, focus changes or device grabs.
 U events=(1<<2)|(1<<3)|(1<<15)|(1<<16)|(1<<17);
 U create[]={1|(11<<16),panel.id,root,(480-panel.y-panel.h)|(panel.x<<16),
  panel.h|(panel.w<<16),1<<16,0,(1<<1)|(1<<9)|(1<<11),0,1,events};
 U map[]={8|(2<<16),panel.id};
 sendall(create,sizeof create);sendall(map,sizeof map);render();
 long long start=ms(),end=start+120000;
 struct pollfd p={fd,POLLIN,0};
 const char *reason="timeout";
 for(int count=0;count<512;count++){
  int wait=end-ms();
#ifdef TEST_PIPE
  if(wait>1500)wait=1500;
#endif
  if(wait<=0)break;
  int result=poll(&p,1,wait);
  if(!result)break;
  if(result<0||!(p.revents&POLLIN)){rc=6;reason="disconnect";break;}
  unsigned char e[32];receive(e,32);
  int kind=e[0]&127;
  if(kind==0){
   fprintf(stderr,"X error=%d request=%d sequence=%d\n",e[1],e[10],half(e+2));
   reason="error";rc=5;break;
  }
  if(kind==1){
   if(word(e+4)){reason="unexpected reply";rc=7;break;}
   if(!ack++)fprintf(stderr,"Geometry x=%d y=%d width=%d height=%d\n",half(e+12),half(e+14),half(e+16),half(e+18));
  }else if(kind==19)fprintf(stderr,"Mapped\n");
  else if(kind==18||kind==17){reason="unmapped";break;}
  else if(kind==15)fprintf(stderr,"Visibility %d (0 clear, 1 partial, 2 obscured)\n",e[8]);
  else if(kind==12&&word(e+4)==panel.id){
   exposes++;
   if(!half(e+16)&&frames<96)render();
  }else if((kind==4||kind==5)&&word(e+12)==panel.id){
   if(kind==5){releases++;continue;}
   presses++;
   int x=half(e+26),y=panel.h-1-half(e+24);
   if(x>=panel.w||y<0||y>=panel.h)continue;
   if(e[1]!=1)continue;
   if(!hidden&&x>=618&&y>=75){reason="exit tapped";break;}
   if(hidden||(x>=618&&y<69)){
    page=0;hidden=!hidden;
    if(!hidden)reopens++;
    panel.w=hidden?80:720;
    panel.h=hidden?80:144;
    U resize[]={12|(6<<16),panel.id,13,480-panel.y-panel.h,panel.h,panel.w};
    sendall(resize,sizeof resize);
    fprintf(stderr,"Panel %s\n",hidden?"hidden":"opened");
   }else editTap(x,y);
   render();
  }
  if(count==511||frames>=96){reason="event limit";break;}
 }
 close(fd);
 fprintf(stderr,"Elapsed %lld ms. Closed %s frames=%d replies=%d exposures=%d presses=%d releases=%d changes=%d reopens=%d\n",ms()-start,reason,frames,ack,exposes,presses,releases,taps,reopens);
 return rc;
}
