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
 enabled=!access(DIR18 "CONTROL.TXT",F_OK);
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
static int pending;
static void panel(void){
 box(28,28,5,26,amber);
 label(46,26,2,white,"OPENNX");
 label(176,33,0,muted,"CINEMA");
 label(621,32,0,muted,"NX2000    /    18");
 box(28,74,744,1,0x353a42);
 if(review){
  label(32,105,1,amber,"MANUAL    /    CONFIRM CHANGE");
  snprintf(msg,sizeof msg,"%s    %s    >    %s",fields[selected],original,choices[selected][pick]);
  label(32,160,2,white,msg);
  label(32,231,1,white,"Apply only while idle, before recording.");
  label(32,275,0,muted,"Saves one setting and briefly switches from M to S and back.");
  label(32,304,0,muted,"Check Samsung's shooting mode and exposure afterwards.");
  button(8,"CANCEL",0);button(11,"APPLY",1);return;
 }
 label(32,94,0,muted,"EXPOSURE    /    SAVED VALUES");
 label(609,94,0,amber,pending?"LOADING":enabled?"MANUAL EDIT":"READ ONLY");
 const char *titles[]={"Shutter","ISO","White balance","Camera","Frame","Grid","Center","Preview"};
 const char *values[]={shutter,iso,wb,"Refresh",guides?names[ratio]:"Off",grid?"Thirds":"Off",cross?"On":"Off",wide?"800 px":"720 px"};
 for(int i=0;i<8;i++){
  int x=28+i%4*187,y=123+i/4*131;
  box(x,y,182,90,tile);
  int active=i==selected||(i==4&&guides)||(i==5&&grid)||(i==6&&cross);
  label(x+15,y+11,0,muted,titles[i]);
  label(x+15,y+40,2,active?amber:white,i==selected?choices[i][pick]:values[i]);
  if(active)box(x,y+87,182,3,amber);
 }
 label(32,224,0,muted,"FRAMING    /    DISPLAY ONLY");
 label(32,362,0,muted,note?note:recent()?"MP4 activity  /  controls locked":"Tap LIVE VIEW before using the red REC button.");
 button(8,"LIVE VIEW",1);button(9,"SAVE HUD",0);
 button(10,selected>=0?"REVIEW":"HIDE 15s",selected>=0);button(11,"EXIT NX",0);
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
 if(i==3){selected=-1;if(!recent())pending=1;else note="Wait for MP4 activity to stop";}
 if(i==4){if(!guides){guides=1;ratio=0;}else if(ratio==3)guides=0;else ratio++;}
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
