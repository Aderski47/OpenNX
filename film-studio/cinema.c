// Host-only extension. Compile with -I pointing at nx-film-studio/sim.
#ifdef __linux__
#include <sys/socket.h>
#undef AF_UNIX
#undef SOCK_STREAM
#endif
#define sim_key stock_key
#define sim_touch stock_touch
#define sim_init stock_init
#define sim_render_rgba stock_render
#include "sim_bridge.c"
#undef sim_key
#undef sim_touch
#undef sim_init
#undef sim_render_rgba

static int recording,ss,iso,wb;
static const char *const speeds[]={"1/50","1/60","1/100","1/125"};
static const char *const sensitivities[]={"AUTO","100","200","400","800","1600","3200"};
static const char *const balance[]={"Auto","Daylight","Cloudy","Fluor W","Fluor N","Fluor D","Tungsten","Custom"};
const char *cinema_name(int id){return id>=0&&id<FILM_STOCK_COUNT?FILM_STOCKS[id].name:"";}
int cinema_develop(int id,uint8_t *pixels,int bytes){
 if(!pixels||bytes!=360*240*3||id<1||id>=FILM_STOCK_COUNT)return 0;
 mfilm_apply_look_rgb(pixels,360,240,id,NULL);return 1;
}
enum {DASH, FILMS, LIVE, DUO};
static int screen,profile,pal,preset,blend,guide;
static const char *const modes[]={"VIDEO","M","AUTO","P","A","S"};
static const char *const formats[][5]={
 {"1080 / 30p","810 / 24p","720 / 60p","720 / 30p","480 / 30p"},
 {"1080 / 25p","810 / 24p","720 / 50p","720 / 25p","480 / 25p"}
};
static const char *const styles[]={"AVERAGE","SCREEN","MULTIPLY"};
static const char *const frames[]={"OFF","16:9","2.35","2.39"};
static const uint32_t ink=0xff0d1015,accent=0xffffb448,dim=0xffacb7c5,slate=0xff20262e;
static void choice(int x,int y,int w,const char *title,const char *value,int state){
 fill_rect(x,y,w,74,state==1?accent:state==0?slate:0xff15191f);
 draw_text(x+12,y+11,title,2,state==1?ink:dim);
 draw_text(x+12,y+37,value,3,state==1?ink:state==0?C_WHITE:dim);
 if(state>=0)draw_text_right(x+w-10,y+11,">",2,state==1?ink:accent);
}
static void dashboard(void){

 fill_rect(0,0,LW,LH,ink);
 fill_rect(24,20,4,26,accent);
 draw_text(40,20,"OPENNX",3,C_WHITE);draw_text(184,23,"CINEMA",2,accent);
 draw_text_right(774,23,"NX2000    /    SIMULATOR",2,dim);
 for(int i=0;i<6;i++){
  int x=24+i*126;
  fill_rect(x,74,120,52,i==profile?accent:slate);
  draw_text_center_v(x+60,100,modes[i],3,i==profile?ink:C_WHITE);
 }
 const int manual=profile==0||profile==1||profile==5;
 choice(24,148,246,"SHUTTER",manual?speeds[ss]:"AUTO",manual?0:-1);
 choice(277,148,246,"ISO",profile==2?"AUTO":sensitivities[iso],profile==2?-1:0);
 choice(530,148,246,"WHITE BALANCE",profile==2?"AUTO":balance[wb],profile==2?-1:0);
 choice(24,230,246,"MOVIE SIZE",formats[pal][preset],profile?-1:0);
 choice(277,230,246,"SYSTEM",pal?"PAL":"NTSC",profile?-1:0);
 choice(530,230,246,"FRAME GUIDE",frames[guide],0);
 draw_text(24,332,"Tap > to cycle.   H changes view.   REC is simulated.",2,dim);
 choice(24,382,246,"CAMERA","LIVE VIEW",1);
 choice(277,382,246,"LOOKS","FILM",0);
 choice(530,382,246,"TWO IMAGES","DOUBLE EXP",0);
}
void sim_init(void){
 stock_init();screen=DASH;profile=guide=blend=0;pal=1;preset=1;
 ss=wb=recording=0;iso=4;
}
static void view(int n){
 screen=n;g_view=n==FILMS?VIEW_FILM_PREVIEW:VIEW_PILL;
}
void sim_key(int k){
 if(k==3){view(LIVE);recording=!recording;}
 if(k==1&&!recording)view(screen==DASH?LIVE:DASH);
}
void sim_touch(int e,int x,int y){
 if(recording)return;
 if(e!=4||x<0||x>=LW||y<0||y>=LH)return;
 if(screen==LIVE){
  if(y<65&&x<150)view(DASH);
  else if(x>=g_pill_x&&x<g_pill_x+168&&y>=g_pill_y&&y<g_pill_y+44)view(FILMS);
  return;
 }
 if(screen==FILMS){
  if(x<100&&y<48)view(LIVE);
  else if(x>=514&&x<650&&y<48)g_view=g_view==VIEW_FILM_LIVE?VIEW_FILM_PREVIEW:VIEW_FILM_LIVE;
  else if(y>260){g_film_active_idx=(g_film_active_idx+15+(x<400?-1:1))%16+1;film_sync_browse_to_active();}
  return;
 }
 if(screen==DUO){
  if(y>=382&&y<456&&x>=24&&x<270)view(DASH);
  else if(y>=382&&y<456&&x>=277&&x<523)blend=(blend+1)%3;
  return;
 }
 if(x<24)return;
 if(y>=74&&y<126&&(x-24)%126<120&&(x-24)/126<6){
  profile=(x-24)/126;
  return;
 }
 int col=(x-24)/253;if(col>2||(x-24)%253>=246)return;

 if(y>=148&&y<222&&profile!=2){
  if(col==0&&(profile<=1||profile==5)){
   ss=(ss+1)%4;
  }
  if(col==1)iso=(iso+1)%7;
  if(col==2)wb=(wb+1)%8;
 }
 if(y>=230&&y<304){
  if(!col&&!profile)preset=(preset+1)%5;
  if(col==1&&!profile)pal^=1;
  if(col==2)guide=(guide+1)%4;
 }
 if(y>=382&&y<456)view(col==0?LIVE:col==1?FILMS:DUO);
}
static uint8_t pair[2][360*240*3];
static int images;
int cinema_image(int slot,const uint8_t *rgb,int size){
 if(slot<0||slot>1||!rgb||size!=360*240*3)return 0;
 memcpy(pair[slot],rgb,size);images|=1<<slot;return 1;
}
void sim_render_rgba(uint8_t *out){
 if(screen==FILMS){stock_render(out);return;}
 if(screen==DASH)dashboard();
 if(screen==LIVE){
  memset(canvas,0,sizeof canvas);
  fill_rect(0,0,150,52,ink);if(!recording)render_floating_pill();
  draw_text(24,17,recording?"REC SIM":"< HOME",2,recording?0xffff5533:accent);
  draw_text_center(400,450,formats[pal][preset],2,C_WHITE);draw_text_right(775,17,modes[profile],2,dim);
  if(guide){int h=guide==1?405:guide==2?306:301;
   fill_rect(40,(480-h)/2,720,1,accent);fill_rect(40,(480+h)/2,720,1,accent);}
 }
 if(screen==DUO){
  fill_rect(0,0,800,480,ink);draw_text(24,26,"DOUBLE EXPOSURE",3,accent);
  if(images==3){
   for(int i=0;i<360*240;i++){
    uint32_t rgb=0xff;
    for(int j=0;j<3;j++){
     int a=pair[0][i*3+j],b=pair[1][i*3+j];
     rgb=rgb*256+(blend==0?(a+b+1)/2:blend==1?255-(255-a)*(255-b)/255:a*b/255);
    }
    canvas[88+i/360][220+i%360]=rgb;
   }
  }else draw_text_center(400,200,"Load two RGB frames in the host.",2,C_WHITE);
  choice(24,382,246,"MENU","BACK",0);choice(277,382,246,"BLEND",styles[blend],1);
 }
 for(int i=0;i<800*480;i++){
  uint32_t px=canvas[i/800][i%800];
  out[4*i]=px>>16;out[4*i+1]=px>>8;out[4*i+2]=px;out[4*i+3]=px>>24;
 }
}
