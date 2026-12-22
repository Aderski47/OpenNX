// MIT. Read-only X11 diagnostics on the camera's local display.
#include <stdio.h>
#include <stdint.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <signal.h>
#include <stdlib.h>
static int fd,tx;
static unsigned u16(const unsigned char *s){return s[0]+256u*s[1];}
static unsigned u32(const unsigned char *s){return u16(s)+(u16(s+2)<<16);}
static void transfer(int sending,void *p,int n){
 while(n>0){
  int k=sending?write(tx,p,n):read(fd,p,n);
  if(k<=0){printf("X11 %s incomplete errno=%d\n",sending?"send":"reply",k?errno:0);exit(3);}
  p=(char*)p+k;n-=k;
 }
}
int main(void){
 setbuf(stdout,NULL);
 puts("ARM running");
 signal(SIGPIPE,SIG_IGN);signal(SIGALRM,SIG_DFL);alarm(4);
#ifdef TEST_PIPE
 fd=0;tx=1;
 // test protocol writes go to a separate file descriptor
 tx=3;
#else
 struct sockaddr_un addr={.sun_family=AF_UNIX,.sun_path="/tmp/.X11-unix/X0"};
 fd=tx=socket(AF_UNIX,SOCK_STREAM,0);
 if(fd<0||connect(fd,(void*)&addr,sizeof addr)){printf("Local X connection errno=%d\n",errno);return 1;}
#endif
 puts("Local X connected");
 uint16_t hello[6]={'l',11};
 transfer(1,hello,12);
 unsigned char h[8];static unsigned char s[65536];
 transfer(0,h,8);
 unsigned size=u16(h+6)*4;
 printf("X setup status=%u bytes=%u\n",h[0],size);
 if(h[0]!=1||size<32||size>sizeof s)return 2;
 transfer(0,s,size);
 unsigned off=32+((u16(s+16)+3)&~3u),screen=off+8*s[21];
 if(!s[20]||screen+40>size)return 2;
 unsigned char *r=s+screen;
 unsigned w=u16(r+20),height=u16(r+22),depth=r[38],bits=0,pad=0;
 for(unsigned i=off;i<screen;i+=8)if(s[i]==depth){bits=s[i+1];pad=s[i+2];}
 printf("Root %ux%u depth=%u bpp=%u pad=%u byteOrder=%u maxUnits=%u\n",w,height,depth,bits,pad,s[22],u16(s+18));
 int ok=w==480&&height==800&&s[22]==0&&u16(s+18)>=500&&
 (u32(s+8)&63)==63&&!(u32(s+4)&63)&&pad==32&&
 ((depth==24&&bits==32)||(depth==16&&bits==16));
 printf("Alpha1 setup conditions %s\n",ok?"MATCH":"MISMATCH");
 // X11 QueryExtension only. No event subscriptions or input access.
 unsigned char q[24]={98,0,6,0,15,0,0,0,'X','I','n','p','u','t','E','x','t','e','n','s','i','o','n'};
 unsigned char reply[32];
 transfer(1,q,sizeof q);transfer(0,reply,sizeof reply);
 if(reply[0]!=1){puts("Extension query inconclusive");return 4;}
 printf("XInputExtension advertised=%u\n",reply[8]);
 puts("No windows created. Touch and REC require manual check.");
 return 0;
}
