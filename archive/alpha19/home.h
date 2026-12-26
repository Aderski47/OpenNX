// Only request plain HOME after checking the camera-specific XF86Search mapping.
static int home;
static void bindHome(void){
 if(!access(DIR19 "TOUCH.TXT",F_OK))return;
 U map[]={101|(2<<16),225|(1<<8)};
 unsigned char r[32];sendall(map,sizeof map);receive(r,32);
 if(!r[0])return;
 if(r[0]!=1||word(r+4)>64)exit(8);
 U syms[64]={0};receive(syms,word(r+4)*4);
 if(syms[0]!=0x1008ff1b)return;
 U req[]={33|(4<<16),root,(225<<16)|(1u<<24),1,43|(1<<16)};
 sendall(req,sizeof req);receive(r,32);
 if(!r[0]){receive(r,32);puts("HOME busy: touch fallback");return;}
 home=r[0]==1;
 printf("HOME mapping accepted=%d\n",home);
}
