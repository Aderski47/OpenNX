// Bounded ISO BMFF metadata reader. Video timing from stts in track time units.
#include <dirent.h>
#include <strings.h>
#include <sys/stat.h>
typedef uint64_t FileSize;
typedef struct { FileSize pos,end; } Span;
static FILE *movieFile;
static int budget;
static char clip[48]="No MP4",rate[48]="Unavailable",sizeText[48]="Unavailable";
static int readAt(Span a,FileSize off,void *dst,unsigned len){
 return a.end>=a.pos && off<=a.end-a.pos && len<=a.end-a.pos-off &&
 fseeko(movieFile,(off_t)(a.pos+off),SEEK_SET)==0 && fread(dst,1,len,movieFile)==len;
}
static U be(const unsigned char *b){
 return ((U)b[0]<<24)|((U)b[1]<<16)|(b[2]<<8)|b[3];
}
static int findBox(Span *list,const char *type,Span *result){
 unsigned char b[16];
 while(--budget>0 && readAt(*list,0,b,8)){
  FileSize n=be(b),header=8,room=list->end-list->pos;
  if(n==1){
   if(!readAt(*list,8,b+8,8))return 0;
   n=((FileSize)be(b+8)<<32)|be(b+12);header=16;
  }else if(!n)n=room;
  if(n<header||n>room)return 0;
  FileSize pos=list->pos;
  list->pos+=n;
  if(!memcmp(b+4,type,4)){*result=(Span){pos+header,pos+n};return 1;}
 }
 return 0;
}
static int child(Span a,const char *name,Span *r){return findBox(&a,name,r);}
static int inspect(FileSize bytes){
 Span all={0,bytes},moov,tr,md,hd,mh,mi,st,ts,sd,entry;
 unsigned char b[16];budget=4096;
 if(!child(all,"moov",&moov))return 0;
 while(findBox(&moov,"trak",&tr)){
  if(!child(tr,"mdia",&md)||!child(md,"hdlr",&hd)||!readAt(hd,8,b,4)||memcmp(b,"vide",4))continue;
  if(!child(md,"mdhd",&mh)||!readAt(mh,0,b,1)||b[0]>1||!readAt(mh,b[0]?20:12,b,4))return 0;
  U scale=be(b);
  if(!scale||!child(md,"minf",&mi)||!child(mi,"stbl",&st)||!child(st,"stts",&ts)||
   !readAt(ts,0,b,8)||be(b)!=0)return 0;
  U count=be(b+4);
  if(!count||count>4096)return 0;
  FileSize samples=0,ticks=0;U first=0;int variable=0;
  for(U i=0;i<count;i++){
   if(!readAt(ts,8+8*i,b,8))return 0;
   U frames=be(b),delta=be(b+4);
   if(!frames||!delta||samples+frames>10000000)return 0;
   if(i&&delta!=first)variable=1;
   first=delta;samples+=frames;ticks+=(FileSize)frames*delta;
  }
  double fps=(double)samples*scale/ticks;
  if(fps<0.1||fps>1000)return 0;
  snprintf(rate,sizeof rate,"%.3f fps",fps);
  fprintf(stderr,"MP4 frames=%llu scale=%u ticks=%llu varied=%d mean=%s\n",
   (unsigned long long)samples,scale,(unsigned long long)ticks,variable,rate);
  if(child(st,"stsd",&sd)&&sd.end-sd.pos>=8){
   sd.pos+=8;
   if((child(sd,"avc1",&entry)||child(sd,"avc3",&entry))&&readAt(entry,24,b,4)){
    unsigned w=(b[0]<<8)|b[1],h=(b[2]<<8)|b[3];
    if(w&&h&&w<=8192&&h<=8192)snprintf(sizeText,sizeof sizeText,"%u x %u",w,h);
   }
  }
  return 1;
 }
 return 0;
}
static int checkMovie(const char *path){
 movieFile=fopen(path,"rb");if(!movieFile)return 0;
 struct stat sb;
 int ok=!fstat(fileno(movieFile),&sb)&&S_ISREG(sb.st_mode)&&sb.st_size>0&&inspect(sb.st_size);
 fclose(movieFile);return ok;
}
static void scan(const char *rootDir){
 DIR *rootDirp=opendir(rootDir);
 if(!rootDirp){strcpy(clip,"No DCIM");return;}
 int left=4096;struct dirent *d,*f;char best[256]="";time_t newest=0;
 while(left>0&&(d=readdir(rootDirp))){
  left--;char sub[160];struct stat sb;
  if(*d->d_name=='.'||snprintf(sub,sizeof sub,"%s/%s",rootDir,d->d_name)>=(int)sizeof sub||
      lstat(sub,&sb)||!S_ISDIR(sb.st_mode))continue;
  DIR *dir=opendir(sub);if(!dir)continue;
  while(left>0&&(f=readdir(dir))){
   left--;char p[256];size_t n=strlen(f->d_name);
   if(n<5||n>40||*f->d_name=='.'||strcasecmp(f->d_name+n-4,".mp4"))continue;
   snprintf(p,sizeof p,"%s/%.40s",sub,f->d_name);
   if(lstat(p,&sb)||!S_ISREG(sb.st_mode))continue;
   if(!best[0]||sb.st_mtime>newest||(sb.st_mtime==newest&&strcmp(p,best)>0)){
    strcpy(best,p);newest=sb.st_mtime;
   }
  }
  closedir(dir);
 }
 closedir(rootDirp);
 if(!left){strcpy(clip,"Scan limit");return;}
 if(!*best)return;
 char *name=strrchr(best,'/')+1;
 if(strlen(name)>16||strspn(name,"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789._-")!=strlen(name))
  strcpy(clip,"Latest MP4");
 else strcpy(clip,name);
 if(!checkMovie(best))strcpy(rate,"Unreadable");
}
