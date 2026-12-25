// Two most recent camera JPEGs. A short-edge preview stays in the UI.
#include <setjmp.h>
#include <fcntl.h>
#include <jpeglib.h>
static jmp_buf fault;
static struct jpeg_decompress_struct dec;
static struct jpeg_compress_struct enc;
static struct jpeg_error_mgr jerr;
static unsigned char *layer[2];
static int bw,bh,blendStyle;
static char saved[32];
static void badjpeg(j_common_ptr c){(void)c;longjmp(fault,1);}
static void releaseLayers(void){
 for(int i=0;i<2;i++){free(layer[i]);layer[i]=NULL;}
 saved[0]=0;
}
static int decode(FILE *fp,int i){
 memset(&dec,0,sizeof dec);
 dec.err=jpeg_std_error(&jerr);jerr.error_exit=badjpeg;
 if(setjmp(fault)){jpeg_destroy_decompress(&dec);return 0;}
 jpeg_create_decompress(&dec);jpeg_stdio_src(&dec,fp);jpeg_read_header(&dec,TRUE);
 if(dec.num_components!=3||dec.progressive_mode||dec.arith_code||jpeg_has_multiple_scans(&dec)||
    dec.image_width>6000||dec.image_height>6000||dec.image_width*dec.image_height>24000000)longjmp(fault,1);
 dec.scale_num=1;dec.scale_denom=4;dec.out_color_space=JCS_RGB;
 jpeg_start_decompress(&dec);
 if(!i){bw=dec.output_width;bh=dec.output_height;}
 if(bw!=dec.output_width||bh!=dec.output_height||dec.output_components!=3||bw*bh>1510000)longjmp(fault,1);
 layer[i]=malloc(3*bw*bh);if(!layer[i])longjmp(fault,1);
 while(dec.output_scanline<bh){
  JSAMPROW row=layer[i]+3*bw*dec.output_scanline;
  if(jpeg_read_scanlines(&dec,&row,1)!=1)longjmp(fault,1);
 }
 jpeg_finish_decompress(&dec);jpeg_destroy_decompress(&dec);return !jerr.num_warnings;
}
static int loadPair(void){
 releaseLayers();
 char paths[2][160]={{0}};time_t ts[2]={0};
 DIR *d=opendir(DCIM);if(!d)return 0;
 struct dirent *a,*b;int left=2048;
 while(left>0&&(a=readdir(d))){
  left--;if(*a->d_name=='.'||strlen(a->d_name)>40)continue;
  char sub[90];struct stat st;
  snprintf(sub,sizeof sub,DCIM "/%.40s",a->d_name);
  if(lstat(sub,&st)||!S_ISDIR(st.st_mode))continue;
  DIR *f=opendir(sub);if(!f)continue;
  while(left>0&&(b=readdir(f))){
   left--;size_t len=strlen(b->d_name);
   if(len<5||len>40||*b->d_name=='.'||strcasecmp(b->d_name+len-4,".jpg"))continue;
   char p[160];snprintf(p,sizeof p,"%s/%.40s",sub,b->d_name);
   if(lstat(p,&st)||!S_ISREG(st.st_mode))continue;
   for(int j=0;j<2;j++)if(!*paths[j]||st.st_mtime>ts[j]||(st.st_mtime==ts[j]&&strcmp(p,paths[j])>0)){
    if(!j){strcpy(paths[1],paths[0]);ts[1]=ts[0];}
    strcpy(paths[j],p);ts[j]=st.st_mtime;break;
   }
  }
  closedir(f);
 }
 closedir(d);if(!left)return 0;
 for(int j=0;j<2;j++){
  FILE *f=fopen(paths[j],"rb");if(!f){releaseLayers();return 0;}
  struct stat st;int ok=!fstat(fileno(f),&st)&&st.st_size>0&&st.st_size<=33554432&&decode(f,j);
  fclose(f);if(!ok){releaseLayers();return 0;}
 }
 return 1;
}
static int mix(int n){
 int a=layer[0][n],b=layer[1][n];
 return blendStyle==1?255-(255-a)*(255-b)/255:blendStyle==2?a*b/255:(a+b+1)/2;
}
static int encode(FILE *f){
 memset(&enc,0,sizeof enc);enc.err=jpeg_std_error(&jerr);jerr.error_exit=badjpeg;
 if(setjmp(fault)){jpeg_destroy_compress(&enc);return 0;}
 jpeg_create_compress(&enc);jpeg_stdio_dest(&enc,f);
 enc.image_width=bw;enc.image_height=bh;enc.input_components=3;enc.in_color_space=JCS_RGB;
 jpeg_set_defaults(&enc);jpeg_set_quality(&enc,94,TRUE);jpeg_start_compress(&enc,TRUE);
 unsigned char line[4500];
 while(enc.next_scanline<bh){
  for(int j=0;j<3*bw;j++)line[j]=mix(3*bw*enc.next_scanline+j);
  JSAMPROW row=line;if(!jpeg_write_scanlines(&enc,&row,1))longjmp(fault,1);
 }
 jpeg_finish_compress(&enc);jpeg_destroy_compress(&enc);return 1;
}
static int savePair(void){
 if(!layer[1]||*saved)return 0;
 for(int n=1;n<=999;n++){
  char file[96];snprintf(file,sizeof file,DIR19 "DUO%03d.JPG",n);
  int outfd=open(file,O_CREAT|O_EXCL|O_WRONLY,0600);
  if(outfd<0){if(errno==EEXIST)continue;return 0;}
  FILE *f=fdopen(outfd,"wb");if(!f){close(outfd);unlink(file);return 0;}
  int ok=encode(f);if(fclose(f)||!ok){unlink(file);return 0;}
  snprintf(saved,sizeof saved,"Saved DUO%03d.JPG",n);return 1;
 }
 return 0;
}
