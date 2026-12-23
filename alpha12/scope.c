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
#include <sys/stat.h>
#include <strings.h>
#include <dirent.h>
#include <setjmp.h>
#include <jpeglib.h>
#ifndef TEST_PIPE
#define DCIM "/mnt/mmc/DCIM"
#else
#define DCIM "DCIM"
#endif
static int regular(const char *file){
    struct stat st;
    return !lstat(file,&st)&&S_ISREG(st.st_mode)&&st.st_size>0&&st.st_size<=32*1024*1024;
}
static int choose(char *file){
    DIR *root=opendir(DCIM "");
    if(!root)return 0;
    struct dirent *d,*f;
    struct stat st;
    time_t newest=0;
    int budget=4096;
    while(budget-->0&&(d=readdir(root))){
        char sub[80];
        if(d->d_name[0]=='.'||strlen(d->d_name)>32)continue;
        snprintf(sub,sizeof sub,DCIM "/%.32s",d->d_name);
        if(lstat(sub,&st)||!S_ISDIR(st.st_mode))continue;
        DIR *dir=opendir(sub);
        if(!dir)continue;
        while(budget-->0&&(f=readdir(dir))){
            size_t n=strlen(f->d_name);
            if(n<5||n>48||f->d_name[0]=='.'||strcasecmp(f->d_name+n-4,".jpg"))continue;
            char p[160];
            snprintf(p,sizeof p,"%s/%.48s",sub,f->d_name);
            if(!regular(p)||lstat(p,&st))continue;
            if(!*file||st.st_mtime>newest||(st.st_mtime==newest&&strcmp(p,file)>0)){
                newest=st.st_mtime;strcpy(file,p);
            }
        }
        closedir(dir);
    }
    closedir(root);
    return budget>=0&&*file!=0;
}
#include "media.h"
#include "settings.h"
#include "exif.h"
static int scopes,pattern;
static Rect panel={40,40,720,244,0};
static int hidden,reopens,taps,frames,presses,releases,exposes,ack;
static unsigned hist[256],wave[256][116],pixels[168][288];
static int valid,graph,style,level[]={95,90,70,50,0},tw,th;
static char title[28]="No JPEG";
static int waiting,tests; static U expected[8192];
static jmp_buf jf;
static void fail(j_common_ptr p){(void)p;longjmp(jf,1);}
static struct jpeg_decompress_struct dec;
static unsigned char row[2700];
static int decode(FILE *f){
 struct jpeg_error_mgr err;
 memset(&dec,0,sizeof dec);
 dec.err=jpeg_std_error(&err);err.error_exit=fail;
 if(setjmp(jf)){jpeg_destroy_decompress(&dec);return 0;}
 jpeg_create_decompress(&dec);jpeg_stdio_src(&dec,f);jpeg_read_header(&dec,TRUE);
 if(dec.num_components!=3||dec.progressive_mode||dec.arith_code||jpeg_has_multiple_scans(&dec)||
   dec.image_width>6400||dec.image_height>6400||(uint64_t)dec.image_width*dec.image_height>24000000)longjmp(jf,1);
 dec.scale_num=1;dec.scale_denom=8;dec.out_color_space=JCS_RGB;
 jpeg_start_decompress(&dec);
 int w=dec.output_width,h=dec.output_height;
 if(w<1||h<1||w>900||h>900||dec.output_components!=3)longjmp(jf,1);
 memset(hist,0,sizeof hist);memset(wave,0,sizeof wave);
 tw=288;th=tw*h/w;if(th>168){th=168;tw=th*w/h;}
 if(tw<1||th<1)longjmp(jf,1);
 for(int y=0,j=0;y<h;y++){
  unsigned char *ptr=row;
  if(jpeg_read_scanlines(&dec,&ptr,1)!=1)longjmp(jf,1);
  for(int x=0;x<w;x++){
   unsigned char *p=row+3*x;
   int l=(2126*p[0]+7152*p[1]+722*p[2]+5000)/10000;
   hist[l]++;wave[x*256/w][115-l*115/255]++;
  }
  while(j<th&&j*h/th==y){
   for(int i=0;i<tw;i++){
    unsigned char *p=row+3*(i*w/tw);
    pixels[j][i]=(p[0]<<16)|(p[1]<<8)|p[2];
   }j++;
  }
 }
 jpeg_finish_decompress(&dec);jpeg_destroy_decompress(&dec);
 return !err.num_warnings;
}
static void load(void){
 strcpy(photoSS,"--");strcpy(photoISO,"--");strcpy(photoF,"--");
 clearReadings();
#ifdef TEST_PIPE
 FILE *prefs=fopen("mock.txt","r");
 if(prefs){preferences(prefs);fclose(prefs);}
#else
 FILE *prefs=popen("/usr/bin/prefman dump 1 2>/dev/null","r");
 if(prefs){preferences(prefs);if(pclose(prefs))clearReadings();}
#endif
 strcpy(clip,"No MP4");strcpy(rate,"--");strcpy(sizeText,"--");
 scan(DCIM);
 fprintf(stderr,"Movie %s | %s | %s\n",clip,rate,sizeText);
 char path[160]={0};valid=0;strcpy(title,"No JPEG");
 if(!choose(path))return;
 FILE *f=fopen(path,"rb");
 if(f){valid=decode(f);if(valid){rewind(f);exif(f);}fclose(f);}
 strcpy(title,valid?"Saved JPEG":"Unreadable JPEG");
 const char *n=strrchr(path,'/')+1;
 if(valid&&strlen(n)<=17&&strspn(n,"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-")==strlen(n))strcpy(title,n);
 fprintf(stderr,"JPEG decoded=%d name=%s ExposureTime=%s ISO=%s aperture=%s\n",valid,title,photoSS,photoISO,photoF);
}
static void plot(void){
 int x=panel.x,y=panel.y;
 int w=pattern?288:tw,h=pattern?168:th,t=level[style];
 static unsigned bins[256],trace[256][116];
 memset(bins,0,sizeof bins); memset(trace,0,sizeof trace);
 unsigned peak=0,marked=0,max=1;
 label(x+16,y+8,0,amber,pattern?"TEST PATTERN  /  SYNTHETIC":"JPEG");
 if(!pattern)label(x+69,y+8,0,white,title);
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  U rgb=pattern?(i/36)*255/7*0x010101u:pixels[j][i];
  unsigned l=(2126*(rgb>>16)+7152*((rgb>>8)&255)+722*(rgb&255)+5000)/10000;
  if(l>peak)peak=l;
  if(++bins[l]>max)max=bins[l];
  trace[i*256/w][115-l*115/255]++;
  if(t&&l*100>=255u*t){rgb=(i+j)%14<7?amber:0x030405;marked++;}
  px[y+34+(168-h)/2+j][x+16+(288-w)/2+i]=rgb;
 }
 char pct[55];
 if(t&&marked)snprintf(pct,sizeof pct,"ZEBRA %d%%   /   %u pixels",t,marked);
 else if(t)snprintf(pct,sizeof pct,"ZEBRA %d%%   /   no highlights",t);
 else strcpy(pct,"ZEBRA OFF");
 label(x+16,y+211,0,white,pct);
 label(x+327,y+8,0,white,graph?"OPENNX  /  HISTOGRAM":"OPENNX  /  WAVEFORM");
 int a=x+327,b=y+38;
 box(a,b,256,116,0x080a0c);
 for(int i=0;i<=4;i++){box(a,b+i*115/4,256,1,0x343a44);box(a+i*255/4,b,1,116,0x343a44);}
 for(int i=0;i<256;i++){
  if(graph){
   int bar=(bins[i]*115+max-1)/max;
   box(a+i,b+116-bar,1,bar,0x87cafa);
  }else for(int j=0;j<116;j++)if(trace[i][j])box(a+i,b+j,1,2,0x7be6cb);
 }
 if(t){if(graph)box(a+255*t/100,b,1,116,amber);else box(a,b+115-115*t/100,256,1,amber);}
 snprintf(pct,sizeof pct,"Peak %.1f%%    /    %d x %d",peak*100.0/255,w,h);
 label(a,y+160,0,muted,pct);
 label(a,y+190,0,amber,"Tap image to set zebra level");
 label(a,y+212,0,muted,"Tap graph to switch scopes");
 fprintf(stderr,"Source=%s graph=%s threshold=%d peak=%u marked=%u total=%d\n",pattern?"pattern":"JPEG",graph?"hist":"wave",t,peak,marked,w*h);
}
static void dashboard(int x,int y){
 const char *head[]={"MODE","SAVED SS","ISO","WB","DEG @ 24"};
 const char *values[]={expert,shutter,iso,wb,angle};
 int offset[]={18,99,221,330,493};
 for(int i=0;i<5;i++){
  label(x+offset[i],y+10,0,muted,head[i]);
  label(x+offset[i],y+32,2,i==1?amber:white,values[i]);
 }
 box(x+16,y+72,578,1,0x39404b);
 label(x+18,y+84,0,amber,"LAST JPEG");
 label(x+18,y+111,0,white,title);
 label(x+217,y+84,0,muted,"EXIF TIME");
 label(x+217,y+111,1,white,photoSS);
 label(x+365,y+84,0,muted,"ISO");
 label(x+365,y+111,1,white,photoISO);
 label(x+493,y+84,0,muted,"APERTURE");
 label(x+493,y+111,1,white,photoF);
 box(x+16,y+149,578,1,0x39404b);
 label(x+18,y+165,0,amber,"LAST MP4");
 label(x+18,y+191,0,white,clip);
 label(x+217,y+165,0,muted,"FRAME SIZE");
 label(x+217,y+191,1,white,sizeText);
 label(x+421,y+165,0,muted,"AVG RATE");
 label(x+421,y+191,1,white,rate);
}
static void render(void){
 int x=panel.x,y=panel.y;
 box(x,y,panel.w,panel.h,dark);box(x,y,4,panel.h,amber);
 if(hidden)label(x+24,y+24,2,amber,"Fn");
 else{
  if(!scopes)dashboard(x,y);
  else{
  if(valid||pattern)plot();else{
   label(x+20,y+25,2,white,title);
   label(x+20,y+76,1,muted,"Take a JPEG with Samsung, wait for it to save,");
   label(x+20,y+104,1,muted,"then tap HOME and LOAD.");
  }


  }
  const char *keys[]={scopes?"HOME":"LOAD",scopes?(pattern?"JPEG":"BARS"):"SCOPE","HIDE","EXIT"};
  for(int i=0;i<4;i++){
   box(x+612,y+4+i*60,102,55,tile);
   label(x+631,y+20+i*60,1,i<2?amber:white,keys[i]);
  }
 }
 paint(panel);frames++;
 if(!hidden&&scopes&&pattern&&!waiting&&tests<4){
  // Compare 128x64 pixels of the generated bars with their X display readback.
  for(int i=0;i<128;i++)for(int j=0;j<64;j++)expected[i*64+j]=px[177-j][214+i];
  U q[]={73|(2<<8)|(5<<16),root,302|(214<<16),64|(128<<16),0xffffff};
  sendall(q,sizeof q);waiting=1;
 }
}
static int readProbe(unsigned char *e){
 if(!waiting||word(e+4)!=8192||e[1]!=24)return 0;
 U sample[8192];receive(sample,sizeof sample);waiting=0;
 unsigned same=0;
 for(int i=0;i<8192;i++)if((sample[i]&0xffffff)==expected[i])same++;
 tests++;
 fprintf(stderr,"Bar readback %d matching=%u/8192\n",tests,same);
 return 1;
}
static long long ms(void){
 struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);
 return t.tv_sec*1000LL+t.tv_nsec/1000000;
}
int main(void){
 signal(SIGPIPE,SIG_IGN);signal(SIGALRM,SIG_DFL);alarm(140);
 fprintf(stderr,"ARM started\n");
 load();
 int rc=setup();
 if(rc||depth!=24){fprintf(stderr,"Setup failed %d\n",rc);return rc?rc:2;}
 panel.id=base+2;
 fprintf(stderr,"A12 alpha=FF (32bpp) depth=%d bpp=%d\n",depth,bpp);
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
   if(!readProbe(e)){reason="unexpected reply";rc=7;break;}
   ack++;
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
   if(!hidden&&x>=612&&y>=180){reason="exit tapped";break;}
   if(hidden||(x>=612&&y>=120)){
    hidden=!hidden;
    if(!hidden)reopens++;
    panel.w=hidden?80:720;
    panel.h=hidden?80:244;
    U resize[]={12|(6<<16),panel.id,13,480-panel.y-panel.h,panel.h,panel.w};
    sendall(resize,sizeof resize);
    fprintf(stderr,"Panel %s\n",hidden?"hidden":"opened");
   }else if(x>=612&&y>=60){
    if(scopes)pattern=!pattern;
    else {scopes=1;pattern=1;}
    style=0;graph=0;
   }else if(x>=612){
    if(scopes)scopes=0;
    else {load();taps++;}
   }else if(!scopes)continue;
   else if((valid||pattern)&&x<320)style=(style+1)%5;
   else if(valid||pattern)graph=!graph;
   else continue;
   render();
  }
  if(count==511||frames>=96){reason="event limit";break;}
 }
 close(fd);
 fprintf(stderr,"Elapsed %lld ms. Closed %s frames=%d replies=%d exposures=%d presses=%d releases=%d changes=%d reopens=%d\n",ms()-start,reason,frames,ack,exposes,presses,releases,taps,reopens);
 return rc;
}
