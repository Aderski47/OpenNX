// Saved preference snapshot, NX2000 1.18 community mappings.
// Never write to preferences or retain a raw dump.
#include <ctype.h>
static char shutter[32]="Unavailable",iso[32]="Unavailable",wb[32]="Unavailable",expert[32]="Unavailable";
static void preferences(FILE *in){
 char row[512];int lines=0;
 enum {SS,I1,I3,WB,STEP,MODE};
 const unsigned key[]={16,100,108,116,544,1152};
 U value[6]={0},mask[6]={0};
 while(fgets(row,sizeof row,in)){
  if(++lines>1024)continue;
  char *p=strchr(row,'[');unsigned addr;
  if(!p||strlen(p)<10||p[9]!=']'||sscanf(p,"[%8x]",&addr)!=1||addr>1152)continue;
  p+=10;
  while(*p&&addr<1156){
   while(isspace((unsigned char)*p))p++;
   if(!isxdigit((unsigned char)*p)||!isxdigit((unsigned char)p[1]))break;
   unsigned byte;if(sscanf(p,"%2x",&byte)!=1)break;
   for(int j=0;j<6;j++)if(addr>=key[j]&&addr-key[j]<4){
    int k=addr-key[j];value[j]|=(U)byte<<(8*k);mask[j]|=1u<<k;
   }
   addr++;p+=2;
  }
 }
 if(mask[MODE]==15&&value[MODE]<4){
  snprintf(expert,sizeof expert,"%c","PASM"[value[MODE]]);
  if(value[MODE]>=2&&mask[SS]==15){
   const int denom[]={25,30,40,50,60,80,100,125,160,200,250,320,400,500,640,800,1000,1250,1600,2000,2500,3200,4000};
   for(int j=0;j<23;j++)if(value[SS]==(U)(((14+j)*16+1)/3))snprintf(shutter,sizeof shutter,"1/%d",denom[j]);
  }
 }
 if(mask[STEP]==15&&value[STEP]<2){
  int k=value[STEP]?I3:I1;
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
