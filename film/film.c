// OpenNX Film 0.2.0-alpha.1. Original photo recipes. MIT.
// The caller supplies a card directory. Only process an explicit one-shot job.
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <strings.h>
#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <sys/resource.h>
#include <jpeglib.h>

typedef unsigned char u8;
typedef struct {
    const char *name;
    int sat, grain, glow, curve[9], low[3], high[3];
} Look;
static const Look looks[] = {
    {"AMBER", 91, 5, 9, {9,35,66,102,138,172,202,227,248}, {-4,1,7}, {10,4,-9}},
    {"NIGHT", 109, 8, 48, {4,22,53,90,131,165,199,231,251}, {-9,5,12}, {8,1,-5}},
    {"SLIDE", 122, 3, 0, {2,19,49,89,134,178,214,239,253}, {-2,1,3}, {3,0,-3}},
    {"SILVER", 0, 10, 0, {5,18,47,86,132,178,213,239,250}, {0,0,0}, {0,0,0}}
};
static u8 clip(int x){return x<0?0:x>255?255:x;}
static int lum(const u8 *p){return (54*p[0]+183*p[1]+19*p[2]+128)>>8;}
static uint32_t seed;
static int noise(void){
    seed=seed*1664525u+1013904223u;
    return (int)(seed>>24)-128;
}
static void grade(const Look *l,const u8 *src,u8 *dst,int halo){
    int y=lum(src), k=y/32, t=y%32;
    int base=l->curve[k]+(l->curve[k+1]-l->curve[k])*t/32;
    int grain=(noise()+noise()+noise())*l->grain/256;
    for(int c=0;c<3;c++){
        int tint=(l->low[c]*(255-y)+l->high[c]*y)/255;
        int bloom=halo*l->glow*(255-y)/(255*255);
        dst[c]=clip(base+(src[c]-y)*l->sat/100+tint+grain+
                    (c==0?bloom:c==1?bloom/5:0));
    }
}
// Separable radius-6 blur of bright highlights for red edge glow.
static void glow(const u8 *rgb,u8 *h,int w,int n){
    u8 *tmp=malloc((size_t)w*n);
    if(!tmp)exit(3);
    for(int y=0;y<n;y++)for(int x=0;x<w;x++){
        int sum=0,count=0;
        for(int j=x-6;j<=x+6;j++)if(j>=0&&j<w){
            sum+=clip((lum(rgb+3*(y*w+j))-204)*5);count++;
        }
        tmp[y*w+x]=sum/count;
    }
    for(int y=0;y<n;y++)for(int x=0;x<w;x++){
        int sum=0,count=0;
        for(int j=y-6;j<=y+6;j++)if(j>=0&&j<n){sum+=tmp[j*w+x];count++;}
        h[y*w+x]=sum/count;
    }
    free(tmp);
}
static int regular(const char *file){
    struct stat st;
    return !lstat(file,&st)&&S_ISREG(st.st_mode)&&st.st_size>0&&st.st_size<=32*1024*1024;
}
static int choose(char *file){
    if(regular("INPUT.JPG")){strcpy(file,"INPUT.JPG");return 1;}
    DIR *root=opendir("../../DCIM");
    if(!root)return 0;
    struct dirent *d,*f;
    struct stat st;
    time_t newest=0;
    int budget=4096;
    while(budget-->0&&(d=readdir(root))){
        char sub[80];
        if(d->d_name[0]=='.'||strlen(d->d_name)>32)continue;
        snprintf(sub,sizeof sub,"../../DCIM/%.32s",d->d_name);
        if(lstat(sub,&st)||!S_ISDIR(st.st_mode))continue;
        DIR *dir=opendir(sub);
        if(!dir)continue;
        while(budget-->0&&(f=readdir(dir))){
            size_t n=strlen(f->d_name);
            if(n<5||n>48||f->d_name[0]=='.'||strcasecmp(f->d_name+n-4,".jpg"))continue;
            char p[160];
            snprintf(p,sizeof p,"%s/%.48s",sub,f->d_name);
            if(!regular(p)||lstat(p,&st))continue;
            if(!*file||st.st_mtime>newest||(st.st_mtime==newest&&strcmp(p,file)>0)){
                newest=st.st_mtime;strcpy(file,p);
            }
        }
        closedir(dir);
    }
    closedir(root);
    return *file!=0;
}
static void develop(const Look *l,const u8 *rgb,const u8 *h,int w,int n){
    char name[32];
    snprintf(name,sizeof name,"%s.JPG",l->name);
    int fd=open(name,O_WRONLY|O_CREAT|O_EXCL,0644);
    if(fd<0){fprintf(stderr,"Cannot create %s. Archive previous results.\n",name);exit(4);}
    FILE *out=fdopen(fd,"wb");
    if(!out)exit(4);
    struct jpeg_compress_struct enc;
    struct jpeg_error_mgr err;
    enc.err=jpeg_std_error(&err);
    jpeg_create_compress(&enc);
    jpeg_stdio_dest(&enc,out);
    enc.image_width=w;enc.image_height=n;enc.input_components=3;enc.in_color_space=JCS_RGB;
    jpeg_set_defaults(&enc);jpeg_set_quality(&enc,94,TRUE);
    jpeg_start_compress(&enc,TRUE);
    u8 *row=malloc(3*w);
    if(!row)exit(3);
    seed=943;
    for(int y=0;y<n;y++){
        for(int x=0;x<w;x++){
            int i=y*w+x;
            grade(l,rgb+3*i,row+3*x,h[i]);
        }
        jpeg_write_scanlines(&enc,&row,1);
    }
    jpeg_finish_compress(&enc);jpeg_destroy_compress(&enc);
    free(row);
    if(fflush(out)||fsync(fd)||fclose(out))exit(4);
    printf("Saved %s\n",name);
}
int main(void){
    if(access("RUN.TXT",F_OK)||!access("DONE.TXT",F_OK))return 0;
    // Claim before decoding. A second invocation cannot claim the same job.
    if(rename("RUN.TXT","DONE.TXT"))return 1;
    alarm(25);
    struct rlimit lim={32*1024*1024,32*1024*1024};
    if(setrlimit(RLIMIT_AS,&lim))return 2;
    struct statvfs fs;
    if(statvfs(".",&fs)||(uint64_t)fs.f_bavail*fs.f_frsize<32*1024*1024){
        fprintf(stderr,"Need 32 MiB free.\n");return 2;
    }
    char file[160]={0};
    if(!choose(file)){fprintf(stderr,"No input JPEG.\n");return 2;}
    FILE *in=fopen(file,"rb");
    if(!in)return 2;
    struct jpeg_decompress_struct dec;
    struct jpeg_error_mgr err;
    dec.err=jpeg_std_error(&err);
    jpeg_create_decompress(&dec);
    jpeg_stdio_src(&dec,in);
    jpeg_read_header(&dec,TRUE);
    if(dec.progressive_mode||dec.arith_code||dec.num_components!=3||
       dec.image_width>6000||dec.image_height>6000||
       (uint64_t)dec.image_width*dec.image_height>22000000||jpeg_has_multiple_scans(&dec)){
        fprintf(stderr,"Use a single-scan RGB or YCbCr JPEG up to 22 MP.\n");return 2;
    }
    dec.scale_num=1;dec.scale_denom=4;dec.out_color_space=JCS_RGB;
    jpeg_start_decompress(&dec);
    int w=dec.output_width,n=dec.output_height;
    if(w>1500||n>1500||dec.output_components!=3)return 2;
    u8 *rgb=malloc(3*w*n),*h=malloc(w*n);
    if(!rgb||!h)return 3;
    while(dec.output_scanline<dec.output_height){
        u8 *row=rgb+3*w*dec.output_scanline;
        jpeg_read_scanlines(&dec,&row,1);
    }
    jpeg_finish_decompress(&dec);
    int bad=err.num_warnings;
    jpeg_destroy_decompress(&dec);fclose(in);
    if(bad){fprintf(stderr,"Input JPEG had decode warnings.\n");return 2;}
    printf("Input %s. Preview %d x %d.\n",file,w,n);
    glow(rgb,h,w,n);
    for(int i=0;i<4;i++)develop(&looks[i],rgb,h,w,n);
    free(rgb);free(h);puts("COMPLETE");return 0;
}
