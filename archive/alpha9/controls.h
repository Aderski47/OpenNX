// Only issue fixed shooting commands after a separate confirmation.
// Readback checks saved values. Optical exposure is not measured here.
static int page,choice,oldSS;
static char oldMode;
static const char *notice;
static const char *commands[]={"Program","Manual","1/50 s","1/100 s"};
static int issue(int id){
#ifdef TEST_PIPE
 if(getenv("FAIL"))return 0;
 if(!getenv("STALE")){
  if(id<2)fakeM=id;
  else fakeSS=id==2?91:107;
 }
 return 1;
#else
 switch(id){
  case 0:return system("/usr/bin/st key mode p >/dev/null 2>&1")==0;
  case 1:return system("/usr/bin/st key mode m >/dev/null 2>&1")==0;
  case 2:return system("/usr/bin/prefman set 1 0x0010 l 91 >/dev/null 2>&1")==0;
  case 3:return system("/usr/bin/prefman set 1 0x0010 l 107 >/dev/null 2>&1")==0;
 }
 return 0;
#endif
}
static int eligible(int p){
 if(p==1)return expert[0]=='M'||expert[0]=='P';
 return expert[0]=='M'&&(rawSS==91||rawSS==107||rawSS==80||rawSS==96||rawSS==101);
}
static void editTap(int x,int y){
 if(!page){
  notice=NULL;
  if(y<70&&x>=10&&x<224){
   refreshValues();
   int p=x<100?1:2;
   if(!eligible(p)){fprintf(stderr,"Edit blocked page=%d mode=%s shutterCode=%d\n",p,expert,rawSS);notice="Use M and a supported shutter";return;}
   oldMode=expert[0];oldSS=rawSS;page=p;
  }else if(x>=481&&x<608&&y>=79&&y<136){
   taps++;refreshValues();
  }else if(y<70)notice="Read only   /   edit MODE or SHUTTER";
  return;
 }
 if(y<73)return;
 if(((page==3&&x<200)||(page!=3&&x>=400&&x<610))){page=0;notice=NULL;return;}
 if(page<=2){
  if(x<10||x>=390)return;
  choice=(page-1)*2+(x>=200);
  page=3;return;
 }
 if(x<402||x>=608)return;
 page=0;
 refreshValues();
 if(!eligible(choice<2?1:2)||expert[0]!=oldMode||(choice>=2&&rawSS!=oldSS)){
  notice="Changed since selection. Check again.";return;
 }
 int target=choice==2?91:107;
 if(choice<2?expert[0]==(choice?'M':'P'):rawSS==target){
  notice="Already saved. Check Samsung.";return;
 }
 fprintf(stderr,"Confirmed request %s\n",commands[choice]);
 int ok=issue(choice);
#ifndef TEST_PIPE
 usleep(600000);
#endif
 refreshValues();
 int match=choice<2?expert[0]==(choice?'M':'P'):rawSS==target;
 fprintf(stderr,"Command ok=%d preference match=%d\n",ok,match);
 if(!ok||!match)notice="Unconfirmed. Check Samsung before shooting.";
 else notice=choice<2?"Mode read back. Verify on Samsung.":"Saved only. HIDE to check Samsung.";
}
static void editor(int x,int y){
 const char *heading=page==1?"Shooting mode":page==2?"Manual shutter preference":commands[choice];
 label(x+18,y+6,2,white,heading);
 label(x+18,y+40,0,muted,page==3?"Idle only. Verify in Samsung after saving.":"Choose a saved setting. Never apply during REC.");
 if(page==3){
  box(x+402,y+74,206,62,0x392c1a);
  label(x+468,y+94,1,amber,choice<2?"APPLY":"SAVE");
 }else for(int i=0;i<2;i++){
  box(x+12+190*i,y+74,184,62,0x392c1a);
  label(x+45+190*i,y+94,1,amber,commands[(page-1)*2+i]);
 }
 int left=page==3?12:402;box(x+left,y+74,206,62,tile);label(x+left+60,y+94,1,white,"CANCEL");
}
