#include "control.h"
enum {HOME,MODE,SPEED,REVIEW,QUIT,RESULT};
enum {W=72,Y=54,STEP=62,H=STEP*6};
static int page,guides;
static const char *result;
static const char *shortWB(void){
 if(!strcmp(wb,"Tungsten"))return "Tung.";
 if(!strncmp(wb,"Fluor",5))return "Fluor";
 return wb;
}
static void mark(int side,int row,int icon,const char *text,U ink){
 int x=side?800-W:0,y=Y+row*STEP;
 for(int i=0;i<32;i++)for(int j=0;j<32;j++)
  if(icons[icon][j*32+i]>85)px[y+5+j][x+W/2-16+i]=ink;
 int width=0;
 for(const char *p=text;*p;p++)width+=font[0][*p-32][0];
 if(width<=W-2)label(x+(W-width)/2,y+37,0,ink,text);
}
static void edge(int side){
 if(side){
  mark(1,0,6,guides?names[ratio]:"Frame",amber);
  mark(1,1,7,grid?"On":"Grid",amber);
  mark(1,2,8,cross?"On":"Center",amber);
  mark(1,3,9,wide?"800":"720",amber);
  mark(1,4,10,"15s",amber);
  mark(1,5,11,"Exit",amber);
 }else if(page==HOME){
  mark(0,0,0,expert,amber);mark(0,1,1,shutter,amber);
  mark(0,2,2,iso,white);mark(0,3,3,shortWB(),white);
  mark(0,4,4,!strcmp(movieSize,"--")?"--":movieSize+strlen(movieSize)-(!strcmp(movieSize,"1920 x 1080")?4:3),white);
  mark(0,5,5,"Read",amber);
 }else{
  if(page==MODE||page==SPEED){
   mark(0,0,page==MODE?0:1,page==MODE?"P":"1/50",amber);
   mark(0,1,page==MODE?0:1,page==MODE?"M":"1/100",amber);
  }else if(page==REVIEW){
   mark(0,0,option<2?0:1,option<2?(option?"M":"P"):target[option],white);
   mark(0,2,14,"Idle only",white);mark(0,3,12,"Apply",amber);
  }else if(page==QUIT)mark(0,3,11,"End NX",amber);
  else mark(0,2,14,result,white);
  mark(0,5,13,"Back",amber);
 }
}
static void action(int side,int row){
 if(side){
  page=HOME;
  if(row==0){if(!guides){guides=1;ratio=2;}else{ratio=(ratio+1)%5;if(ratio==2)guides=0;}}
  if(row==1)grid^=1;
  if(row==2)cross^=1;
  if(row==3)wide^=1;
  if(row==4){clean=1;deadline=now()+15*TICK/2;}
  if(row==5)page=QUIT;
 }else if(page==HOME){
  if(row==5)refresh();
  if(row<2){
   refresh();
   if(eligible(row*2))page=row?SPEED:MODE;
   else{result=row?"Need M":"Check";page=RESULT;}
  }
 }else if(row==5)page=HOME;
 else if((page==MODE||page==SPEED)&&row<2){
  option=row+(page==SPEED?2:0);prior=expert[0];beforeSS=rawSS;
  page=REVIEW;printf("staged %s\n",target[option]);
 }else if(page==REVIEW&&row==3){
  const char *msg=apply();printf("result %s\n",msg);
  result=!strncmp(msg,"Saved",5)?"Saved":!strncmp(msg,"Already",7)?"Same":"Check";
  page=RESULT;
 }else if(page==QUIT&&row==3)done=1;
 menu=page!=HOME;
 if(menu)deadline=now()+6*TICK;
}
