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
static int active,hidden,guide=2,grid,centre=1,mode,angle=1,wb;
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
static Rect areas[20];
static int n;
static void area(int x,int y,int w,int h,U c){
 areas[n++]=(Rect){x,y,w,h,0};
 box(x,y,w,h,c);
}
static void line(int x,int y,int w,int h){
 area(x,y,w,h,0x191919);
 box(x,y,w>2?w:1,h>2?h:1,white);
}
static void draw(void){
 n=0;
 if(hidden){
  int top=mode==2?0:(mode?15:71),left=mode==2?40:0,w=800-2*left,h=480-2*top;
  if(guide==1||guide==2||guide==4){
   int ratio=guide==1?185:(guide==2?239:235);
   int a=(480-w*100/ratio)/2;
   if(a<top){
    left=(800-h*ratio/100)/2;w=800-2*left;
    line(left,top,2,h);line(798-left,top,2,h);
   }
   if(a<top)a=top;
   top=a;h=480-2*a;
   line(left,a,w,2);line(left,478-a,w,2);
  }else if(guide==3){
   int a=(800-h*9/16)/2;
   left=a;w=800-2*a;
   line(a,top,2,h);line(798-a,top,2,h);
  }
  if(grid)for(int i=1;i<=2;i++){
   line(left+w*i/3,top,2,h);line(left,top+h*i/3,w,2);
  }
  if(centre){line(388,239,24,2);line(399,228,2,24);}
  area(714,396,76,68,dark);label(736,415,2,amber,"Fn");return;
 }
 area(0,246,800,234,dark);
 box(16,264,4,19,amber);
 label(30,262,1,white,"OPENNX   /   CINEMA");
 label(269,265,0,muted,"REFERENCE ONLY");
 label(533,262,1,amber,"GUIDES");
 label(711,262,1,white,"EXIT");
 const char *names[]={"FRAME","GRID","CENTER","FORMAT TARGET","SHUTTER TARGET","WB NOTE"};
 const char *values[]={
  (const char*[]){"Off","1.85:1","2.39:1","9:16","2.35:1"}[guide],
  grid?"Thirds":"Off",centre?"Cross":"Off",
  (const char*[]){"24p   /   810","30p   /   1080","Photo   3:2"}[mode],
  mode==2?"Manual":(mode?(const char*[]){"1/120   90 deg","1/60   180 deg","1/30   360 deg"}:
  (const char*[]){"1/100   86 deg","1/50   173 deg","1/25   346 deg"})[angle],
  (const char*[]){"5600 K","4300 K","3200 K","6500 K"}[wb]};
 for(int i=0;i<6;i++){
  int x=12+260*(i%3),y=302+86*(i/3);
  box(x,y,254,80,i==active?0x362919:tile);
  if(i==active)box(x,y,4,80,amber);
  label(x+16,y+10,0,i!=active?muted:amber,names[i]);
  label(x+16,y+34,2,i!=active?white:amber,values[i]);
 }
}
static int tap(int x,int y){
 if(hidden){if(x>=714&&x<790&&y>=396&&y<464)hidden=0;return 1;}
 if(y<246)return 1;
 if(y<302){if(x>=668)return 0;if(x>=490)hidden=1;return 1;}
 if(x<12||x>=792||y>=474||(x-12)%260>=254||(y-302)%86>=80)return 1;
 active=(x-12)/260+3*((y-302)/86);
 switch(active){
 case 0:guide=(guide+1)%5;break;
 case 1:grid=!grid;break;
 case 2:centre=!centre;break;
 case 3:mode=(mode+1)%3;break;
 case 4:if(mode!=2)angle=(angle+1)%3;break;
 case 5:wb=(wb+1)%4;break;
 }
 return 1;
}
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
 static uint16_t buf[32768];
 int stride=((a.h*bpp+31)/32)*4;
 int count=(limit>16384?16384:limit)-6;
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
   if(bpp==32){buf[k]=c;buf[k+1]=c>>16;}
   else buf[k]=((c>>8)&0xf800)|((c>>5)&0x7e0)|((c>>3)&31);
  }
  sendall(buf,bytes);start+=rows;
 }
}
static void refresh(void){
 static int bank;
 for(int i=0;i<n;i++){U d[]={4|(2<<16),areas[i].id};sendall(d,sizeof d);}
 bank=24-bank;draw();
 for(int i=0;i<n;i++){
  Rect *a=&areas[i];a->id=base+2+bank+i;
  U mask=(1<<15)|((!hidden||i==n-1)?(1<<2):0);
  U create[]={1|(11<<16),a->id,root,(480-a->y-a->h)|(a->x<<16),a->h|(a->w<<16),
    1<<16,0,(1<<1)|(1<<9)|(1<<11),0,1,mask};
  U map[]={8|(2<<16),a->id};
  sendall(create,sizeof create);sendall(map,sizeof map);
 }
}
int main(int argc,char **argv){
 if(argc>1){
  hidden=!strcmp(argv[1],"guides");
  if(hidden)grid=1;
  draw();printf("P6\n800 480\n255\n");
  for(int y=0;y<480;y++)for(int x=0;x<800;x++){
   U c=px[y][x];putchar(c>>16);putchar(c>>8);putchar(c);
  }
  return 0;
 }
 alarm(60);
 int status=setup();if(status)return status;
 refresh();
 for(;;){
  unsigned char e[32];receive(e,32);
  if(!e[0])return 5;
  if(e[0]==12){
   for(int i=0;i<n;i++)if(word(e+4)==areas[i].id)paint(areas[i]);
  }else if(e[0]==4&&e[1]==1&&word(e+12)==areas[n-1].id){
   if(!tap(half(e+22),479-half(e+20)))return 0;
   refresh();
  }
 }
}
