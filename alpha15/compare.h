// Read-only in-session preference comparison. Log selected values only.
#include <ctype.h>
#include <sys/wait.h>
enum {WORDS=512};
typedef struct { U v[WORDS];unsigned char mask[WORDS]; } Sample;
static Sample snaps[4];
static const char *targets[]={"1080p","810p 24","480p VGA","1080p again","DONE"};
static int failed;
static int parse(FILE *f,Sample *s){
 char line[512];int rows=0;
 while(fgets(line,sizeof line,f)){
  if(++rows>1024)continue;
  char *p=strchr(line,'[');unsigned offset;
  if(!p||strlen(p)<10||p[9]!=']'||sscanf(p,"[%8x]",&offset)!=1)continue;
  p+=10;
  while(offset<WORDS*4){
   while(isspace((unsigned char)*p))p++;
   if(!isxdigit((unsigned char)*p)||!isxdigit((unsigned char)p[1]))break;
   unsigned b;if(sscanf(p,"%2x",&b)!=1)break;
   unsigned i=offset/4,k=offset%4;
   s->v[i]|=b<<(8*k);s->mask[i]|=1u<<k;
   offset++;p+=2;
  }
 }
 return !ferror(f)&&s->mask[0x490/4]==15;
}
// Keep only selected setting names. No raw lines, identifiers or image data.
static void list_fields(void){
#ifdef TEST_PIPE
 char text[]="APPPREF_MOV_SIZE_NX2000 value=42\nAPPPREF_PRIVATE_NAME secret\nAPPPREF_CROP_SIZE\n";
 FILE *f=fmemopen(text,strlen(text),"r");
#else
 FILE *f=popen("/usr/bin/prefman info 1 2>/dev/null","r");
#endif
 if(!f)return;
 char line[512];int count=0;
 while(fgets(line,sizeof line,f)){
  char *p=strstr(line,"APPPREF_");
  if(!p||count>=64)continue;
  size_t n=strspn(p,"ABCDEFGHIJKLMNOPQRSTUVWXYZ_0123456789");
  if(n<9||n>96)continue;
  p[n]=0;
  if(strstr(p,"_MOV")||strstr(p,"_VIDEO")||strstr(p,"_FPS")||strstr(p,"_CROP")||
     strstr(p,"_ASPECT")||strstr(p,"_FRAME_RATE")||strstr(p,"_RESIZE")||strstr(p,"_SCALER")){
    fprintf(stderr,"Field %s\n",p);count++;
  }
 }
#ifdef TEST_PIPE
 fclose(f);
#else
 pclose(f);
#endif
 fprintf(stderr,"Recognized field names=%d\n",count);
}
static int sample(Sample *s,int step){
 memset(s,0,sizeof *s);
#ifdef TEST_PIPE
 int ids[]={1,3,6,1};
 char data[160];
 snprintf(data,sizeof data,"[00000490] %02X 00 00 00 00 00 00 00\n[00000010] %02X 00 00 00\n",ids[step],step+1);
 FILE *fp=fmemopen(data,strlen(data),"r");
#else
 FILE *fp=popen("/usr/bin/prefman dump 1 2>/dev/null","r");
#endif
 if(!fp)return 0;
 int ok=parse(fp,s);
#ifdef TEST_PIPE
 fclose(fp);
#else
 if(pclose(fp)!=0)ok=0;
#endif
 fprintf(stderr,"Step=%d requested=%s read=%d",step+1,targets[step],ok);
 if(ok)fprintf(stderr," 490=%u",s->v[0x490/4]);
 fprintf(stderr,"\n");
 return ok;
}
static void compare(void){
 int n=0;
 for(unsigned i=0;i<WORDS&&n<32;i++){
  int good=1;
  for(int j=0;j<4;j++)if(snaps[j].mask[i]!=15||snaps[j].v[i]>8192)good=0;
  if(!good)continue;
  U a=snaps[0].v[i],b=snaps[1].v[i],c=snaps[2].v[i],d=snaps[3].v[i];
  if(a==d&&(a!=b||a!=c)){
   fprintf(stderr,"Candidate %03X %u %u %u %u\n",i*4,a,b,c,d);n++;
  }
 }
 fprintf(stderr,"Reversible candidates=%d\n",n);
}
