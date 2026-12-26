// Daily 02. All UI state is session-local. One header and five touch rows.
enum {HOME,FRAME,MEMORY,FOCUS,TIME,CAMERA};
enum {X=8,Y=60,W=332,H=348,ROW=58};
static int page, guides,solid,focal,stop,distance=4;
static long long timer=-1;
static const int mm[]={20,24,28,35,40,45,50};
static const int f10[]={35,40,45,50,56,63,71,80,110,160};
static const int cm[]={50,75,100,150,200,300,500,800,1000,1500,2000};
typedef struct {int on,format,thirds,center,width;} Profile;
static Profile slots[]={{1,2,1,0,0},{1,4,0,1,0}};
static const char *title[]={"OpenNX","Framing","Frame presets","Focus estimate","Tools","Samsung controls"};
static const char *notice;
static void meters(char *out,double v){
 if(v<0)strcpy(out,"INF");
 else if(v>999000)strcpy(out,">999m");
 else snprintf(out,20,"%.2fm",v/1000);
}
static int length(const char *s,int f){
 int n=0;while(*s)n+=font[f][*s++-32][0];return n;
}
static void row(int i,const char *left,const char *right,int active){
 int y=Y+ROW*i;
 box(X,y,W,ROW-1,active?tile:dark);
 if((page==FOCUS&&i<4)||(page==FRAME&&i==1)){
  label(X+12,y+17,1,amber,"-");label(X+W-25,y+17,1,amber,"+");
  label(X+37,y+18,1,white,left);
  label(X+W-42-length(right,1),y+18,1,amber,right);
  return;
 }
 label(X+15,y+18,active?1:0,active?white:muted,left);
 int f=length(right,1)>148?0:1;
 label(X+W-16-length(right,f),y+18,f,active?amber:white,right);
}
static void panel(void){
 char a[24],b[24],c[24],text[64];
 box(X,Y,W,ROW-1,dark);
 box(X,Y,3,ROW-1,amber);
 label(X+15,Y+18,1,amber,"NX");
 label(X+62,Y+18,1,white,title[page]);
 label(X+W-45,Y+17,1,amber,page?"<":"X");
 switch(page){
 case HOME:
  row(1,"Framing",">",1);
  row(2,"Frame presets","A / B   >",1);
  row(3,"Focus estimate",">",1);
  row(4,"Tools",timer<0?">":"Timer   >",1);
  row(5,"Camera","Samsung   >",1);break;
 case FRAME:
  row(1,"Aspect",guides?names[ratio]:"Off",1);
  row(2,"Thirds",grid?"On":"Off",1);
  row(3,"Center",cross?"On":"Off",1);
  row(4,"Preview width",wide?"800 px":"720 px",1);
  row(5,"Clear guides","Reset",1);break;
 case MEMORY:
  for(int k=0;k<2;k++){
   Profile p=slots[k];
   snprintf(text,sizeof text,"%s%s%s",p.on?names[p.format]:"Off",p.thirds?"  #":"",p.center?"  +":"");
   row(1+k,k?"Recall B":"Recall A",text,1);
  }
  row(3,"Save current to A","Save",1);row(4,"Save current to B","Save",1);
  row(5,notice?notice:"This session only","# Grid   + Center",0);break;
 case FOCUS:{
  // Thin-lens estimate in millimetres with a 0.020 mm circle of confusion.
  double f=mm[focal],s=cm[distance]*10,k=f*f*500/f10[stop];
  snprintf(text,sizeof text,"%d mm",mm[focal]);row(1,"Focal length",text,1);
  snprintf(text,sizeof text,"f/%.1f",f10[stop]/10.0);row(2,"Aperture",text,1);
  meters(a,s);row(3,"Distance",a,1);
  meters(a,k*s/(k+s-f));meters(b,k<=s-f?-1:k*s/(k-s+f));meters(c,k+f);
  snprintf(text,sizeof text,"%s - %s",a,b);row(4,"Sharp range",text,0);
  row(5,"Hyperfocal",c,0);break;}
 case TIME:
  row(1,"Stopwatch",timer<0?"Start":"Stop",1);
  row(2,"Background",solid?"Solid":"Glass",1);
  row(3,"Hide overlay","15 sec",1);
  row(4,"Live view","Close",1);
  row(5,"Exit OpenNX","End session",1);break;
 case CAMERA:
  row(1,"Exposure / ISO / WB","Samsung Fn",0);
  row(2,"Size / FPS","Movie Size",0);
  row(3,"Movie Size path","Menu > Movie",0);
  row(4,"Record","Red button",0);
  row(5,"Show native controls","Hide NX",1);break;
 }
}
static void action(int x,int y){
 int i=y/ROW;
 notice=NULL;
 if(i==0){
  if(x<58||page==HOME)menu=0;else page=HOME;
  return;
 }
 int step=x<W/2?-1:1;
 switch(page){
 case HOME:page=i;break;
 case FRAME:
  if(i==1){
   int index=guides?ratio+1:0;
   index=(index+6+step)%6;guides=index!=0;if(index)ratio=index-1;
  }
  if(i==2)grid^=1;
  if(i==3)cross^=1;
  if(i==4)wide^=1;
  if(i==5)grid=cross=guides=0;
  break;
 case MEMORY:
  if(i<=2){
   Profile p=slots[i-1];guides=p.on;ratio=p.format;grid=p.thirds;
   cross=p.center;wide=p.width;menu=0;
  }else if(i<=4){
   slots[i-3]=(Profile){guides,ratio,grid,cross,wide};
   notice=i==3?"A saved":"B saved";
  }break;
 case FOCUS:
  if(i==1)focal=(focal+7+step)%7;
  if(i==2)stop=(stop+10+step)%10;
  if(i==3)distance=(distance+11+step)%11;
  break;
 case TIME:
  if(i==1){timer=timer<0?now():-1;menu=0;}
  if(i==2)solid^=1;
  if(i==3){menu=0;clean=1;deadline=now()+15*TICK/2;}
  if(i==4)menu=0;
  if(i==5)done=1;
  break;
 case CAMERA:if(i==5){menu=0;clean=1;deadline=now()+15*TICK/2;}break;
 }
}
