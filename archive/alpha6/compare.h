// Read-only in-session preference comparison. Log selected values only.
#include <ctype.h>
#include <sys/wait.h>
enum {WORDS=512};
typedef struct { U v[WORDS];unsigned char mask[WORDS]; } Sample;
static Sample snaps[4];
static const char *targets[]={"M  1/50","M  1/100","P","M  1/50","DONE"};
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
 return !ferror(f)&&(s->mask[4]==15||s->mask[5]==15||s->mask[288]==15);
}
static int sample(Sample *s,int step){
 memset(s,0,sizeof *s);
#ifdef TEST_PIPE
 char data[256];
 int a=step==1?107:91;
 snprintf(data,sizeof data,"[00000010] %02X 00 00 00 00 00 00 00\n[00000480] 00 00 00 00 %02X 00 00 00\n",a,step==2?0:3);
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
 fprintf(stderr,"Sample %d requested=%s read=%d",step+1,step<0?"startup":targets[step],ok);
 const unsigned slots[]={0x480,0x10,0x14};
 for(int i=0;i<3;i++){
  unsigned j=slots[i]/4;
  if(s->mask[j]==15)fprintf(stderr," %03X=%d",slots[i],(int)s->v[j]);
 }
 fprintf(stderr,"\n");
 return ok;
}
static void compare(void){
 int modes=0,speeds=0;
 for(unsigned i=0;i<WORDS;i++){
  int good=1;
  for(int j=0;j<4;j++)if(snaps[j].mask[i]!=15)good=0;
  if(!good)continue;
  U a=snaps[0].v[i],b=snaps[1].v[i],c=snaps[2].v[i],d=snaps[3].v[i];
  if(a!=d)continue;
  if(a==b&&a!=c&&a<=15&&c<=15&&modes++<12)
   fprintf(stderr,"Possible mode %03X M=%u P=%u\n",4*i,a,c);
  if(a<=256&&b==a+16&&speeds++<12)
   fprintf(stderr,"Possible shutter %03X 1/50=%u 1/100=%u\n",4*i,a,b);
 }
 fprintf(stderr,"Comparison complete mode_candidates=%d shutter_candidates=%d\n",modes,speeds);
}
