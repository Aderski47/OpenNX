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
static char original[32],msg[128];
static void refresh(void){
 clearReadings();
#ifdef TEST_PIPE
 FILE *f=fopen("prefs","r");
 if(f){preferences(f);fclose(f);}
#else
 FILE *f=popen("/usr/bin/prefman dump 1 2>/dev/null","r");
 if(f){preferences(f);if(pclose(f))clearReadings();}
#endif
 enabled=access(DIR19 "READONLY.TXT",F_OK)!=0;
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
enum {MAIN,VIDEO,GUIDES,PICK,CONFIRM,DUO};
static int page,target,oldPreset,scanned;
static const char *modes[]={"VIDEO","Manual","Auto","Program","Aperture","Shutter"};
static const char *codes[]={"","m","smartauto","p","a","s"};
static const char *formats[]={"1080  25/30p","810  24p","720  50/60p","720  25/30p","480  25/30p"};
static const int ids[]={1,3,4,5,6};
static const char *style[]={"Average","Screen","Multiply"};
static int format(void){for(int j=0;j<5;j++)if(preset==ids[j])return j;return -1;}
static void resetPage(void){
 page=MAIN;selected=-1;pending=0;note=NULL;releaseLayers();
}
static void toggle(void){
 resetPage();clean=0;
 if(menu){menu=0;return;}
 if(writing)return;
 menu=1;deadline=now()+10*TICK;pending=!recent();clearReadings();
}
typedef struct {int id,x,y,w,h;} Hit;
static Hit hits[20];static int count;
static void tileAt(int id,int x,int y,int width,int h,const char *title,const char *sub,int primary){
 int active=id>=0;primary=primary&&active;
 if(active&&count<20)hits[count++]=(Hit){id,x,y,width,h};
 box(x,y,width,h,primary?amber:active?tile:0x16191d);
 if(active&&!primary)box(x,y+h-2,width,2,0x535b65);
 if(sub)label(x+12,y+9,0,primary?dark:muted,sub);
 label(x+12,y+(sub?32:(h-22)/2),1,primary?dark:active?white:muted,title);
 if(active)label(x+width-21,y+(sub?32:(h-22)/2),1,primary?dark:amber,">");
}
static void cell(int id,int col,int y,const char *title,const char *sub){
 tileAt(id,26+col*188,y,182,70,title,sub,0);
}
static void foot(int id,int pos,const char *name,int active){
 tileAt(id,26+pos*188,398,182,58,name,NULL,active);
}
static int editable(void){return enabled&&!recent()&&!pending;}
static void panel(void){
 count=0;
 box(26,24,5,25,amber);label(44,21,2,white,"OPENNX");
 const char *sections[]={"SHOOT","VIDEO","GUIDES","EXPOSURE","CONFIRM","DOUBLE EXPOSURE"};
 label(180,28,1,amber,sections[page]);
 label(558,29,0,muted,home?"HOME   /   Toggle view":"NX   /   Touch control");
 box(26,66,746,1,0x363d45);
 const char *hint="Tap > to open. Dim values are read only.";
 int unlocked=editable();
 if(page==MAIN){
  label(26,80,0,muted,"SHOOTING MODE");
  const char *shortNames[]={"VIDEO","M","AUTO","P","A","S"};
  const char *longNames[]={"Format","Manual","Auto","Program","Aperture","Shutter"};
  for(int i=0;i<6;i++)tileAt(i&&!unlocked?-1:10+i,26+i*125,104,120,70,shortNames[i],longNames[i],0);
  snprintf(msg,sizeof msg,"EXPOSURE    /    Saved expert mode    %s",expert);label(26,193,0,muted,msg);
  for(int i=0;i<3;i++){
   int edit=unlocked&&!strcmp(expert,"M")&&strcmp(current[i],"--");
   cell(edit?20+i:-1,i,218,current[i],fields[i]);
  }
  cell(23,3,218,"Guides","Framing");
  if(!pending&&strcmp(expert,"M"))hint="Choose Manual for exposure edits. Use Samsung for aperture.";
  foot(0,0,"Live view",1);foot(24,1,"Double exp.",0);foot(25,2,"Refresh",0);foot(26,3,"Exit NX",0);
 }else if(page==VIDEO){
  int idx=format();
  label(26,82,1,white,"Resolution + fps");label(275,85,0,muted,"PAL / NTSC     |     Set Video Out in Samsung");
  for(int i=0;i<5;i++)cell(unlocked&&idx>=0&&i!=idx?30+i:-1,i%4,120+84*(i/4),formats[i],i==idx?"SAVED":i==1?"1920 x 810":i==0?"1920 x 1080":i==4?"640 x 480":"1280 x 720");
  if(scanned)snprintf(msg,sizeof msg,"Last read   %.16s   %.22s   %.18s",clip,sizeText,rate);
  else strcpy(msg,"Read MP4 checks the last saved clip.");label(26,300,1,white,msg);
  hint="Saved preset only. Use Live view and the physical REC button.";
  foot(0,0,"Live view",1);foot(1,1,"Back",0);foot(23,2,"Guides",0);foot(27,3,"Read MP4",0);
 }else if(page==GUIDES){
  label(26,95,1,white,"Display only");
  cell(40,0,155,guides?names[ratio]:"Off","Frame");cell(41,1,155,grid?"Thirds":"Off","Grid");
  cell(42,2,155,cross?"On":"Off","Center");cell(43,3,155,wide?"800 px":"720 px","Preview");
  hint="Frame lines leave the recorded image unchanged.";
  foot(0,0,"Live view",1);foot(1,1,"Back",0);foot(44,2,"Save guides",0);foot(45,3,"Hide 15s",0);
 }else if(page==PICK){
  label(26,95,1,white,fields[selected]);
  for(int i=0;choices[selected][i];i++){
   int same=!strcmp(choices[selected][i],original);
   cell(same?-1:50+i,i,156,choices[selected][i],same?"Saved":"Select");
  }
  foot(1,0,"Cancel",0);hint="Choose a value to review before applying.";
 }else if(page==CONFIRM){
  label(26,96,1,amber,"EXPERIMENTAL    /    CAMERA SETTINGS");
  if(target<20)snprintf(msg,sizeof msg,"Switch to %s%s",modes[target-10],target>13?" priority":"");
  else if(target>=30)snprintf(msg,sizeof msg,"Movie preset    %s",formats[target-30]);
  else snprintf(msg,sizeof msg,"%s    %s  >  %s",fields[selected],original,choices[selected][pick]);
  label(26,155,2,white,msg);
  label(26,220,1,white,"Only apply while idle. Settings may persist after shutdown.");
  label(26,262,0,muted,target>=30?"Rate follows PAL / NTSC. Check Movie Size before REC.":target<20?"Check the new mode in Samsung live view.":"Refresh switches briefly from M to S and back. Check exposure.");
  foot(1,0,"Cancel",0);foot(unlocked?60:-1,3,"Apply",1);
  hint="Cancel discards this request.";
 }else{
  if(layer[1]){
   int w=414,h=bh*w/bw;if(h>262){h=262;w=bw*h/bh;}
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
    int n=3*(y*bh/h*bw+x*bw/w);
    px[80+(262-h)/2+y][26+(414-w)/2+x]=(mix(n)<<16)|(mix(n+1)<<8)|mix(n+2);
   }
   snprintf(msg,sizeof msg,"%d x %d   /   JPEG",bw,bh);label(486,110,1,white,msg);
   tileAt(71,486,161,266,66,style[blendStyle],"Blend",0);
   label(486,258,0,amber,*saved?saved:"Preview only");
  }else{
   label(26,127,2,white,"Two photos, one frame");
   label(26,197,1,muted,"Shoot two matching JPEGs in Live view.");
   label(26,236,1,muted,"Return here and load the newest pair.");
  }
  foot(0,0,"Live view",0);foot(1,1,"Back",0);foot(70,2,"Load pair",!layer[1]);
  foot(layer[1]&&!*saved?72:-1,3,"Save copy",layer[1]&&!*saved);
  hint="Quarter-size JPEG saved in OPENNX. Originals stay intact.";
 }
 label(26,357,0,muted,note?note:pending?"Reading saved values...":recent()?"Recent MP4 activity. Changes paused.":hint);
}
static void commit(void){
 int ok=0;
 if(target>=20&&target<23)ok=apply();
 else{
  refresh();movie();
  if(editable()&&target>=30&&target<35&&format()>=0&&preset==oldPreset){
   int id=ids[target-30];
#ifdef TEST_PIPE
   printf("Mock preset %d\n",id);
   ok=!rename("after","prefs");
#else
   char cmd[112];snprintf(cmd,sizeof cmd,"/usr/bin/prefman set 1 0x0490 l %d >/dev/null 2>&1",id);
   ok=!system(cmd);
#endif
   refresh();ok=ok&&preset==id;
  }else if(editable()&&target>=11&&target<=15){
#ifdef TEST_PIPE
   printf("Mock mode %s\n",codes[target-10]);ok=1;
#else
   char cmd[100];snprintf(cmd,sizeof cmd,"/usr/bin/st key mode %s >/dev/null 2>&1",codes[target-10]);
   ok=!system(cmd);usleep(350000);
#endif
   refresh();
  }
 }
 printf("Request %d command or readback=%d\n",target,ok);
 resetPage();page=target>=30?VIDEO:MAIN;
 note=!ok?"Unconfirmed. Check Samsung before continuing.":target<20?"Mode requested. Verify in Samsung live view.":"Saved value matches. Check Samsung before REC.";
}
static void action(int i){
 if(i==0){toggle();return;}
 if(i==1){resetPage();return;}
 if(i==10){scanned=0;page=VIDEO;return;}
 if(i==23){page=GUIDES;return;}
 if(i==24){page=DUO;return;}
 if(i==25){pending=1;return;}
 if(i==26){done=1;return;}
 if(i>=40&&i<=43){
  if(i==40){if(!guides){guides=1;ratio=0;}else if(ratio==3)guides=0;else ratio++;}
  if(i==41)grid^=1;
  if(i==42)cross^=1;
  if(i==43)wide^=1;
  return;
 }
 if(i==45){toggle();clean=1;deadline=now()+15*TICK/2;return;}
 movie();if(recent()){note="MP4 activity. Please wait.";return;}
 if(i==44){note=save()?"Guides saved":"Save failed";return;}
 if(i==27){strcpy(sizeText,"--");strcpy(rate,"--");strcpy(clip,"No MP4");scan(DCIM);scanned=1;return;}
 if(i==70){if(!loadPair())note="Need two matching baseline JPGs. Wait for card writes.";return;}
 if(i==71){blendStyle=(blendStyle+1)%3;saved[0]=0;return;}
 if(i==72){if(!savePair())note="Save failed. Check card space.";return;}
 if(!editable())return;
 if(i>=20&&i<23){
  selected=i-20;originalStep=isoStep;strcpy(original,current[selected]);page=PICK;return;
 }
 if(i>=50&&i<54){pick=i-50;target=selected+20;page=CONFIRM;return;}
 if(i==60){if(page==CONFIRM)commit();return;}
 oldPreset=preset;target=i;page=CONFIRM;
}
