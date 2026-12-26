// Only read exposure, aperture and ISO in the Exif subdirectory.
static char photoSS[24],photoISO[16],photoF[16];
static U get16(const unsigned char *p,int le){
 return le?p[0]+256u*p[1]:p[1]+256u*p[0];
}
static U get32(const unsigned char *p,int le){
 return le?get16(p,1)+(get16(p+2,1)<<16):be(p);
}
static void tags(unsigned char *p,U n){
 if(n<8)return;
 int le=p[0]=='I';
 if(p[0]!=p[1]||(!le&&p[0]!='M')||get16(p+2,le)!=42)return;
 U offset=get32(p+4,le);
 for(int pass=0;pass<2;pass++){
  if(offset<8||offset>n-2)return;
  U count=get16(p+offset,le),next=0;
  if(count>(n-offset-2)/12)return;
  for(U j=0;j<count;j++){
   unsigned char *e=p+offset+2+12*j;
   U id=get16(e,le),type=get16(e+2,le),v=get32(e+8,le);
   if(get32(e+4,le)!=1)continue;
   if(!pass){if(id==0x8769&&type==4)next=v;continue;}
   if(id==0x8827&&type==3&&get16(e+8,le))snprintf(photoISO,sizeof photoISO,"%u",get16(e+8,le));
   if(type!=5||v>n-8||v<8)continue;
   U a=get32(p+v,le),b=get32(p+v+4,le);
   if(!a||!b)continue;
   double t=(double)a/b;
   if(id==0x829a&&t>=0.00001&&t<=3600){
    if(t<1)snprintf(photoSS,sizeof photoSS,"1/%.5g",1/t);
    else snprintf(photoSS,sizeof photoSS,"%.3gs",t);
   }
   if(id==0x829d&&t>0&&t<256)snprintf(photoF,sizeof photoF,"f/%.1f",t);
  }
  offset=next;
 }
}
static void exif(FILE *f){
 static unsigned char buf[65536];
 if(getc(f)!=255||getc(f)!=216)return;
 for(int i=0;i<64&&ftell(f)<2097152;i++){
  if(getc(f)!=255)return;
  int code=getc(f);if(code==218||code==217)return;
  int hi=getc(f),lo=getc(f);if(hi<0||lo<0)return;
  int len=256*hi+lo-2;if(len<0)return;
  if(code==225&&len>=14){
   if(fread(buf,1,len,f)!=(size_t)len)return;
   if(!memcmp(buf,"Exif\0\0",6)){tags(buf+6,len-6);return;}
  }else if(fseek(f,len,SEEK_CUR))return;
 }
}
