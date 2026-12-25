// Desktop library only. Include the pinned NX Film Studio host bridge.
#include "sim_bridge.c"
const char *stock_name(int i){return i>=1&&i<FILM_STOCK_COUNT?FILM_STOCKS[i].name:NULL;}
int develop(unsigned char *image,int w,int h,int stock,int halation){
 if(!image||!stock_name(stock)||w<8||h<8||w>3840||h>2160||w%8||h%8)return 0;
 // The still engine restarts its grain seed for each call. Leave moving grain to post.
 g_mfilm_grain_pct=0;
 g_mfilm_hal_pct=halation?100:0;
 mfilm_apply_look_rgb(image,w,h,stock,NULL);
 return 1;
}
