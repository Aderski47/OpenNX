#include "settings.h"
static const char *choices[][5]={
 {"1/50","1/100",NULL},
 {"200","400","800","1600",NULL},
 {"Daylight","Cloudy","Tungsten","Auto",NULL}
};
static const int values[][4]={{91,107},{2,3,4,5},{1,2,6,0}};
static const char *fields[]={"Shutter","ISO","WB"};
static char *current[]={shutter,iso,wb};
static int selected=-1,pick,review,enabled,originalStep;
static char original[32],msg[80];
static void refresh(void){
 clearReadings();
#ifdef TEST_PIPE
 FILE *f=fopen("prefs","r");
 if(f){preferences(f);fclose(f);}
#else
 FILE *f=popen("/usr/bin/prefman dump 1 2>/dev/null","r");
 if(f){preferences(f);if(pclose(f))clearReadings();}
#endif
 enabled=!access(DIR17 "CONTROL.TXT",F_OK);
}
static int recent(void){return lastWrite>=0&&now()-lastWrite<5*TICK;}
static int apply(void){
 refresh();movie();
 if(!enabled||selected<0||recent()||strcmp(expert,"M")||
    strcmp(original,current[selected])||!strcmp(original,"--")||
    (selected==1&&(isoStep<0||isoStep!=originalStep)))return 0;
 int value=values[selected][pick],field=selected==0?16:selected==2?116:isoStep?108:100;
 if(selected==1&&isoStep)value=1+3*(value-1);
 printf("Manual request %s %s\n",fields[selected],choices[selected][pick]);
#ifdef TEST_PIPE
 printf("Mock %d %d\n",field,value);
 if(rename("after","prefs"))return 0;
#else
 char cmd[120];
 snprintf(cmd,sizeof cmd,"/usr/bin/prefman set 1 0x%04x l %d >/dev/null 2>&1",field,value);
 if(system(cmd)){clearReadings();return 0;}
 if(system("/usr/bin/st key mode s >/dev/null 2>&1"))return 0;
 usleep(250000);
 if(system("/usr/bin/st key mode m >/dev/null 2>&1"))return 0;
 usleep(350000);
#endif
 refresh();
 return !strcmp(expert,"M")&&!strcmp(current[selected],choices[selected][pick]);
}
static void panel(void){
 label(132,138,1,amber,review?"IDLE ONLY":"NX  /  CINEMA");
 if(review){
  snprintf(msg,sizeof msg,"%s   %s  >  %s",fields[selected],original,choices[selected][pick]);
  label(284,138,1,white,msg);
  label(142,194,1,white,"Only apply in Manual before REC.");
  label(142,230,0,muted,"Saves one setting and switches M to S and back.");
  label(142,255,0,muted,"Check Samsung exposure after the switch.");
  button(8,"CANCEL",0);button(11,"APPLY",1);return;
 }
 label(292,140,0,muted,note?note:recent()?"MP4 activity  /  locked":enabled?"Saved values  /  tap to stage":"Saved values  /  read only");
 for(int j=0;j<3;j++){
  int x=122+j*140;
  box(x,176,136,56,tile);
  label(x+10,179,0,muted,fields[j]);
  label(x+10,199,1,j==selected?amber:white,j==selected?choices[j][pick]:current[j]);
 }
 button(3,"REFRESH",0);button(4,names[ratio],1);button(5,"THIRDS",grid);
 button(6,"CENTER",cross);button(7,wide?"800 PX":"720 PX",wide);
 button(8,"BACK",0);button(9,"SAVE HUD",0);
 button(10,selected>=0?"REVIEW":"CLEAN 15s",selected>=0);button(11,"EXIT",0);
}
static void action(int i){
 if(review){
  if(i==8){selected=-1;review=0;}
  if(i==11){
   int ok=apply();
   if(!ok)clearReadings();
   note=ok?"Saved match / check Samsung":"Unconfirmed / check mode and settings";
   printf("Saved match=%d\n",ok);
   selected=-1;review=0;
  }
  return;
 }
 if(i<3){
  if(!enabled||recent()||strcmp(expert,"M")||!strcmp(current[i],"--")){
   note=!enabled?"Read only / use Samsung Fn":"Check Manual and idle state";return;
  }
  if(i!=selected){
   selected=i;pick=0;originalStep=isoStep;strcpy(original,current[i]);
  }else if(!choices[i][++pick])pick=0;
  if(!strcmp(original,choices[i][pick])&&!choices[i][++pick])pick=0;
  note="One change staged  /  tap REVIEW";
 }
 if(i==3){selected=-1;if(!recent())refresh();else note="Wait for MP4 activity to stop";}
 if(i==4)ratio=(ratio+1)%4;
 if(i==5)grid^=1;
 if(i==6)cross^=1;
 if(i==7)wide^=1;
 if(i==8){selected=-1;menu=0;}
 if(i==9)note=recent()?"Wait for MP4 activity to stop":save()?"Guides saved":"Save failed";
 if(i==10){
  if(selected>=0)review=1;
  else{clean=1;menu=0;deadline=now()+15*TICK/2;}
 }
 if(i==11)done=1;
}
