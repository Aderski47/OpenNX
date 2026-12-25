// NX2000 single-rate AVC metadata. No encoder or settings changes.
#define NX_CHECK 20
static uint32_t pressed_at,expire;
static int clip_fd,reads;
static char filename[32],resolution[32],fps[32],frames[32];
static const char *status_text;
typedef struct { uint32_t at,end; } Region;
static uint32_t big(const uint8_t *b){
 return ((uint32_t)b[0]<<24)|((uint32_t)b[1]<<16)|((uint32_t)b[2]<<8)|b[3];
}
static int bytes_at(Region r,uint32_t off,uint8_t *p,uint32_t n){
 if(--reads<0||r.at>r.end||off>r.end-r.at||n>r.end-r.at-off)return 0;
#ifdef HOST_PREVIEW
 extern int host_read(uint32_t,uint8_t*,uint32_t);
 return host_read(r.at+off,p,n);
#else
 return sc3(SYS_LSEEK,clip_fd,r.at+off,0)==(long)(r.at+off)&&read_all(clip_fd,p,n)==0;
#endif
}
static int atom(Region *r,const char *s,Region *out){
 uint8_t b[8];
 while(bytes_at(*r,0,b,8)){
  uint32_t n=big(b),start=r->at;
  if(!n)n=r->end-start;
  if(n<8||n>r->end-start)return 0;
  r->at+=n;
  if(b[4]==s[0]&&b[5]==s[1]&&b[6]==s[2]&&b[7]==s[3]){
   *out=(Region){start+8,r->at};return 1;
  }
 }
 return 0;
}
static int sub(Region r,const char *s,Region *out){return atom(&r,s,out);}
static void clear_check(void){
 str_copy(filename,"No clip",32);str_copy(resolution,"--",32);
 str_copy(fps,"--",32);str_copy(frames,"--",32);
 status_text="Stop recording and wait for the card light to settle.";
}
static int analyze(uint32_t size){
 Region file={0,size},moov,tr,md,hd,mi,st,sd,av,ts;
 uint8_t b[16];reads=160;
 if(!size||size>2147483647u||!sub(file,"moov",&moov))return 0;
 while(atom(&moov,"trak",&tr)){
  if(!sub(tr,"mdia",&md)||!sub(md,"hdlr",&hd)||!bytes_at(hd,8,b,4)||big(b)!=0x76696465)continue;
  if(!sub(md,"mdhd",&hd)||!bytes_at(hd,0,b,1)||b[0]>1||!bytes_at(hd,b[0]?20:12,b,4))return 0;
  uint32_t scale=big(b);
  if(!scale||scale>4000000||!sub(md,"minf",&mi)||!sub(mi,"stbl",&st)||
     !sub(st,"stsd",&sd)||!bytes_at(sd,0,b,8)||big(b+4)!=1)return 0;
  sd.at+=8;
  if(!sub(sd,"avc1",&av)||!bytes_at(av,24,b,4))return 0;
  int w=b[0]*256+b[1],h=b[2]*256+b[3];
  if(!w||!h||!sub(st,"stts",&ts)||!bytes_at(ts,0,b,16)||big(b)||big(b+4)!=1)return 0;
  uint32_t n=big(b+8),delta=big(b+12);
  if(!n||n>10000000||!delta||delta>scale)return 0;
  uint32_t rate=(scale*1000+delta/2)/delta;
  if(rate>240000)return 0;
  char tmp[20];int_to_str(w,resolution);str_cat(resolution," x ",32);
  int_to_str(h,tmp);str_cat(resolution,tmp,32);int_to_str(n,frames);
  int_to_str(rate/1000,fps);str_cat(fps,".",32);
  int_to_str(1000+rate%1000,tmp);str_cat(fps,tmp+1,32);
  status_text="MP4 playback rate. Sensor cadence is unverified.";return 1;
 }
 return 0;
}
static void render_check(void){
 uint32_t a=0xffffb448u;
 fill_rect(0,0,800,480,0xff101318u);
 fill_rect(28,27,4,28,a);draw_text(48,30,"OPENNX",3,C_WHITE);draw_text(190,33,"CLIP CHECK",2,a);
 draw_text_right(770,35,"READ ONLY",2,C_DIM);
 draw_text(30,101,filename,3,C_WHITE);
 const char *head[]={"DIMENSIONS","FPS","FRAMES"};
 const char *val[]={resolution,fps,frames};
 for(int j=0;j<3;j++){
  int x=28+250*j;
  fill_rect(x,155,242,110,0xff222730u);
  draw_text(x+13,172,head[j],2,C_DIM);
  draw_text(x+13,212,val[j],3,j==1?a:C_WHITE);
 }
 draw_text(30,300,status_text,2,C_WHITE);
 draw_text(30,337,"Film looks apply to photos only.",2,C_DIM);
 fill_rect(28,392,358,62,a);fill_rect(408,392,362,62,0xff292e37u);
 draw_text_center_v(207,423,"LIVE VIEW",3,0xff101318u);
 draw_text_center_v(589,423,"READ CLIP",3,C_WHITE);
}
#ifndef HOST_PREVIEW
static void read_clip(void){
 clear_check();status_text="No MP4 in last numbered folder, or scan limit reached.";
 char dir[64],best[32]={0},file[100];if(!find_max_dcim_dir(dir))return;
 long fd=sc3(SYS_OPEN,(long)dir,O_RDONLY,0);if(fd<0)return;
 uint8_t buf[2048];int complete=0;
 for(int k=0;k<32;k++){
  long n=sc3(SYS_GETDENTS64,fd,(long)buf,sizeof buf);
  if(n<=0){complete=n==0;break;}
  for(long off=0;off<n;){
   LinuxDirent64 *d=(LinuxDirent64*)(buf+off);
   if(n-off<20||d->d_reclen<20||d->d_reclen>n-off)goto cleanup;
   const char *s=d->d_name;
   if(s[0]!='.'&&str_len(s)<24&&str_ends_ci(s,".MP4")&&str_cmp(s,best)>0)str_copy(best,s,32);
   off+=d->d_reclen;
  }
 }
cleanup:
 sc1(SYS_CLOSE,fd);
 if(!complete||!best[0])return;
 str_copy(filename,best,32);str_copy(file,dir,100);str_cat(file,"/",100);str_cat(file,best,100);
 status_text="Unsupported or incomplete MP4. No result.";
 clip_fd=sc3(SYS_OPEN,(long)file,O_RDONLY,0);if(clip_fd<0)return;
 long end=sc3(SYS_LSEEK,clip_fd,0,2);
 if(end>0)analyze(end);
 sc1(SYS_CLOSE,clip_fd);
}
#endif
