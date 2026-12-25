#include "sim_bridge.c"
#include "check.h"
static FILE *input;
int host_read(uint32_t pos,uint8_t *dst,uint32_t len){
 return fseek(input,pos,SEEK_SET)==0&&fread(dst,1,len,input)==len;
}
int main(int argc,char **argv){
 if(argc!=3)return 2;
 clear_check();input=fopen(argv[1],"rb");if(!input)return 2;
 fseek(input,0,SEEK_END);long len=ftell(input);
 int ok=len>0&&len<=2147483647&&analyze(len);fclose(input);
 if(!ok)return 1;
 str_copy(filename,"LAST CLIP",32);render_check();
 printf("%s | %s | %s\n",resolution,fps,frames);
 FILE *out=fopen(argv[2],"wb");if(!out)return 2;
 fwrite(canvas,1,sizeof canvas,out);return fclose(out)!=0;
}
