#include "control.h"
enum {HOME,MODE,SPEED,REVIEW,GUIDES};
enum {X=8,Y=60,W=800,H=480};
static int page,guides,solid;
static const char *notice;
static const char *titles[]={"Shooting","Mode","Shutter","Confirm","Framing"};
static void tileAt(int i,const char *key,const char *value,int active){
 int x=24+(i%3)*253,y=98+(i/3)*124;
 box(x,y,244,114,active?tile:0x161920);
 label(x+17,y+15,1,active?white:muted,key);
 label(x+17,y+55,2,active?amber:white,value);
 if(active)label(x+211,y+51,2,amber,">");
}
static void panel(void){
 box(0,0,W,4,amber);
 label(24,27,2,white,titles[page]);
 label(244,35,0,muted,"OPENNX   /   CONTROL 03");
 label(673,29,1,amber,page?"< Back":"Exit NX");
 box(0,374,W,106,0x161920);
 if(page==HOME){
  tileAt(0,"Mode",expert,1);tileAt(1,"Shutter",shutter,1);
  tileAt(2,"ISO   /   Fn",iso,0);tileAt(3,"White balance   /   Fn",wb,0);
  tileAt(4,"Movie   /   Samsung",movieSize,0);
  tileAt(5,"Framing",guides?names[ratio]:"Off",1);
  label(24,350,0,muted,"Saved settings   /   Edit amber values here. Use Samsung for white values.");
  label(25,413,1,amber,"Refresh");
  label(205,413,1,amber,solid?"Solid":"Glass");
  label(401,413,1,amber,"Hide 15s");
 }else if(page==MODE||page==SPEED){
  int i=page==MODE?0:2;
  tileAt(0,"Select",target[i],1);tileAt(1,"Select",target[i+1],1);
  label(24,255,1,white,page==MODE?"Select a shooting mode.":"Manual only. Changes the saved shutter preference.");
  label(24,298,1,muted,"Samsung may keep using a different exposure.");
 }else if(page==REVIEW){
  label(25,116,1,muted,option<2?"SHOOTING MODE":"SAVED SHUTTER");
  label(25,162,2,white,option<2?expert:shutter);
  label(183,162,2,muted,">");label(252,162,2,amber,target[option]);
  label(25,243,1,white,"Apply only while idle in shooting view. Never during REC.");
  label(25,288,1,muted,"This can change camera settings beyond the trial.");
  box(24,394,252,62,amber);label(48,413,1,dark,"Apply while idle");
 }else{
  tileAt(0,"Aspect",guides?names[ratio]:"Off",1);
  tileAt(1,"Thirds",grid?"On":"Off",1);tileAt(2,"Center",cross?"On":"Off",1);
  tileAt(3,"Width",wide?"800 px":"720 px",1);
  tileAt(4,"Guides","Clear",1);
 }
 if(notice)label(23,380,0,white,notice);
 box(604,394,171,62,tile);label(635,413,1,amber,"Live view");
}
static void action(int x,int y){
 notice=NULL;
 if(x>=604&&x<775&&y>=394&&y<456){menu=0;return;}
 if(y<78&&x>=635){
  if(page)page=HOME;else done=1;
  return;
 }
 if(page==REVIEW){
  if(x>=24&&x<276&&y>=394&&y<456){
   notice=apply();page=HOME;
   printf("result %s\n",notice);
  }return;
 }
 if(page==HOME&&y>=400&&y<464){
  if(x<160){refresh();notice="Snapshot refreshed. Dashes mean unknown.";}
  else if(x>=180&&x<350)solid^=1;
  else if(x>=380&&x<550){clean=1;menu=0;deadline=now()+15*TICK/2;}
  return;
 }
 if(x<24||x>=774||y<98||y>=336||(x-24)%253>=244||(y-98)%124>=114)return;
 int i=(y-98)/124*3+(x-24)/253;
 if(page==HOME){
  if(i<2){
   refresh();
   if(eligible(i*2))page=i?SPEED:MODE;
   else notice=i?"Check Manual mode and shutter on Samsung.":"Mode unavailable. Check Samsung.";
  }else if(i==5)page=GUIDES;
  else notice="Use Live view, then Samsung Fn or Menu.";
 }else if(page==MODE||page==SPEED){
  if(i>1)return;
  option=i+(page==SPEED?2:0);prior=expert[0];beforeSS=rawSS;
  page=REVIEW;printf("staged %s\n",target[option]);
 }else if(page==GUIDES){
  if(i==0){if(!guides){guides=1;ratio=2;}else{ratio=(ratio+1)%5;if(ratio==2)guides=0;}}
  if(i==1)grid^=1;
  if(i==2)cross^=1;
  if(i==3)wide^=1;
  if(i==4)guides=grid=cross=0;
 }
}
