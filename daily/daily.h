// Thin lens estimate, distances in mm, circle of confusion 0.020 mm.
static int focal=0,stop=0,distance=4,focusPage,guides;
static const int mm[]={20,24,28,35,40,45,50},f10[]={35,40,45,50,56,63,71,80,110,160},cm[]={50,75,100,150,200,300,500,800,1000,1500,2000};
static long long timer=-1;
static void meters(char *out,double v){
 if(v<0)strcpy(out,"INF");
 else if(v>999000)strcpy(out,">999m");
 else snprintf(out,20,"%.2fm",v/1000);
}
static void panel(void){
 label(134,138,1,amber,focusPage?"FOCUS":"OPENNX");
 if(focusPage){
  char a[20],b[20],c[20],text[96];
  double f=mm[focal],s=cm[distance]*10,k=f*f*500/f10[stop];
  meters(a,k*s/(k+s-f));meters(b,k<=s-f?-1:k*s/(k-s+f));meters(c,k+f);
  snprintf(text,sizeof text,"Near %s    Far %s    Hyperfocal %s",a,b,c);
  label(225,141,0,white,text);
  snprintf(a,sizeof a,"%d mm",mm[focal]);snprintf(b,sizeof b,"f/%.1f",f10[stop]/10.0);
  meters(c,s);
  button(0,a,0);button(1,b,0);button(2,c,0);button(3,"BACK",1);
  button(4,"Lens -",0);button(5,"Iris -",0);button(6,"Focus -",0);button(7,"RESET",0);
  button(8,"Lens +",0);button(9,"Iris +",0);button(10,"Focus +",0);button(11,"LIVE",0);
  return;
 }
 label(245,140,0,muted,"Display tools only    /    Samsung controls REC");
 button(0,guides?names[ratio]:"FRAME OFF",guides);
 button(1,"THIRDS",grid);button(2,"CENTER",cross);button(3,wide?"800 PX":"720 PX",wide);
 button(4,"FOCUS",0);button(5,timer<0?"TIMER":"STOP TIME",timer>=0);
 button(6,"CLEAR",0);button(7,"HIDE 15s",0);
 button(8,"LIVE",1);button(11,"EXIT NX",0);
 label(282,314,0,muted,"Timer runs independently of REC");
}
static void action(int i){
 if(focusPage){
  if(i==3)focusPage=0;
  else if(i==7){focal=stop=0;distance=4;}
  else if(i==11){focusPage=menu=0;}
  else if(i%4<3){
   int *fields[]={&focal,&stop,&distance},counts[]={7,10,11};
   int j=i%4;
   *fields[j]=(*fields[j]+counts[j]+(i>=4&&i<8?-1:1))%counts[j];
  }
  return;
 }
 switch(i){
 case 0: if(!guides){guides=1;ratio=2;}else{ratio=(ratio+1)%5;if(ratio==2)guides=0;}break;
 case 1:grid^=1;break;
 case 2:cross^=1;break;
 case 3:wide^=1;break;
 case 4:focusPage=1;break;
 case 5:timer=timer<0?now():-1;menu=0;break;
 case 6:grid=cross=guides=0;break;
 case 7:menu=0;clean=1;deadline=now()+15*TICK/2;break;
 case 8:menu=0;break;
 case 11:done=1;break;
 }
}
