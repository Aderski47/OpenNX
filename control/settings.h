// Read saved settings from a temporary stream. No raw dump is retained.
#include <ctype.h>
static char shutter[32]="Unavailable",iso[32]="Unavailable",wb[32]="Unavailable",expert[32]="Unavailable";
static int rawSS;
static const char *movieSize;
static int isoStep;
static char angle[32];
static void clearReadings(void){
 movieSize="--"; isoStep=-1; rawSS=-1; strcpy(shutter,"--");strcpy(angle,"--");strcpy(iso,"--");strcpy(wb,"--");strcpy(expert,"?");
}
static void preferences(FILE *in){
 clearReadings();
 char row[512];int lines=0;
 enum {SS,I1,I3,WB,STEP,MODE,OTHER,MOV};
 const unsigned key[]={16,100,108,116,544,64,1156,1168};
 U value[8]={0},mask[8]={0};
 while(fgets(row,sizeof row,in)){
  if(++lines>1024){clearReadings();return;}
  char *p=strchr(row,'[');unsigned addr;
  if(!p||strlen(p)<10||p[9]!=']'||sscanf(p,"[%8x]",&addr)!=1||addr>1168)continue;
  p+=10;
  while(*p&&addr<1172){
   while(isspace((unsigned char)*p))p++;
   if(!isxdigit((unsigned char)*p)||!isxdigit((unsigned char)p[1]))break;
   unsigned byte;if(sscanf(p,"%2x",&byte)!=1)break;
   for(int j=0;j<8;j++)if(addr>=key[j]&&addr-key[j]<4){
    int k=addr-key[j];value[j]|=(U)byte<<(8*k);mask[j]|=1u<<k;
   }
   addr++;p+=2;
  }
 }
 if(mask[MOV]==15){
  if(value[MOV]==1)movieSize="1920 x 1080";
  if(value[MOV]==3)movieSize="1920 x 810";
  if(value[MOV]==6)movieSize="640 x 480";
 }
 // A6 observed two fields tracking M/P. Never infer the active program shutter.
 if(mask[MODE]==15&&mask[OTHER]==15&&value[MODE]==value[OTHER]){
  if(value[MODE]==0)strcpy(expert,"P");
  if(value[MODE]==3){
   strcpy(expert,"M");
   if(mask[SS]==15)rawSS=(int)value[SS];
   if(rawSS==96){strcpy(shutter,"~1/60");strcpy(angle,"~144");}
   if(rawSS==101){strcpy(shutter,"~1/80");strcpy(angle,"~108");}
   if(rawSS==80){strcpy(shutter,"~1/30");strcpy(angle,"~288");}
   if(mask[SS]==15&&(value[SS]==91||value[SS]==107)){
    int d=value[SS]==91?50:100;
    snprintf(shutter,sizeof shutter,"1/%d",d);
    snprintf(angle,sizeof angle,"%.1f",8640.0/d);
   }
  }
 }
 fprintf(stderr,"Raw 040=%d 484=%d 010=%d (missing=-999)\n",
  mask[MODE]==15?(int)value[MODE]:-999,mask[OTHER]==15?(int)value[OTHER]:-999,mask[SS]==15?(int)value[SS]:-999);
 if(mask[STEP]==15&&value[STEP]<2){
  isoStep=value[STEP];int k=isoStep?I3:I1;
  if(mask[k]==15&&value[k]<=(k==I3?25u:9u)){
   const int stops[]={100,125,160,200,250,320,400,500,640,800,1000,1250,1600,2000,2500,3200,4000,5000,6400,8000,10000,12800,16000,20000,25600};
   if(!value[k])strcpy(iso,"Auto");
   else snprintf(iso,sizeof iso,"%d",stops[(value[k]-1)*(k==I3?1:3)]);
  }
 }
 if(mask[WB]==15&&value[WB]<8){
  const char *names[]={"Auto","Daylight","Cloudy","Fluor W","Fluor N","Fluor D","Tungsten","Custom"};
  strcpy(wb,names[value[WB]]);
 }
 fprintf(stderr,"Saved prefs (unverified) expert=%s shutter=%s ISO=%s WB=%s\n",expert,shutter,iso,wb);
}
