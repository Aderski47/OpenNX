#include "settings.h"
#include <sys/wait.h>
#include <fcntl.h>
static int option;
static char prior;
static int beforeSS;
static const char *target[]={"Program","Manual","1/50","1/100"};
#ifdef TEST_PIPE
static int fakeM=1,fakeSS=91;
static int command(int op){
 if(op<0){
  FILE *f=tmpfile();if(!f)return 0;
  fprintf(f,"[00000040] %02x 00 00 00\n[00000484] %02x 00 00 00\n[00000010] %02x 00 00 00\n",fakeM*3,fakeM*3,fakeSS);
  fputs("[00000220] 00 00 00 00\n[00000064] 04 00 00 00\n[00000074] 02 00 00 00\n[00000490] 03 00 00 00\n",f);
  rewind(f);preferences(f);fclose(f);return 1;
 }
 if(getenv("FAIL"))return 0;
 if(!getenv("STALE")){
  if(op<2)fakeM=op;else fakeSS=op==2?91:107;
 }
 return 1;
}
#else
// Fixed shooting controls only. Bound each child and never store the raw dump on SD.
static int command(int op){
 if(op < -1 || op > 3)return 0;
 FILE *f=tmpfile();if(!f)return 0;
 pid_t pid=fork();
 if(pid<0){fclose(f);return 0;}
 if(!pid){
  close(fd);
  if(dup2(fileno(f),1)<0)_exit(126);
  close(2);
  alarm(2);
  if(op==-1)execl("/usr/bin/prefman","prefman","dump","1",(char*)0);
  else if(op<2)execl("/usr/bin/st","st","key","mode",op?"m":"p",(char*)0);
  else execl("/usr/bin/prefman","prefman","set","1","0x0010","l",op==2?"91":"107",(char*)0);
  _exit(127);
 }
 int status=0;long long until=now()+1400;
 for(;;){
  pid_t result=waitpid(pid,&status,WNOHANG);
  if(result==pid)break;
  if(result<0||now()>=until){
   if(!result){kill(pid,SIGKILL);waitpid(pid,&status,WNOHANG);}
   printf("command %d timeout or wait failure\n",op);fclose(f);return 0;
  }
  usleep(15000);
 }
 int ok=WIFEXITED(status)&&WEXITSTATUS(status)==0;
 if(ok&&op==-1){rewind(f);preferences(f);}
 fclose(f);return ok;
}
#endif
static void refresh(void){
 clearReadings();
 int ok=command(-1);
 printf("%lldms snapshot ok=%d mode=%s shutter=%s iso=%s wb=%s movie=%s\n",now()-start,ok,expert,shutter,iso,wb,movieSize);
}
static int eligible(int id){
 return id<2?(expert[0]=='M'||expert[0]=='P'):
 expert[0]=='M'&&(rawSS==91||rawSS==107||rawSS==80||rawSS==96||rawSS==101);
}
static int matches(void){
 return option<2?expert[0]==(option?'M':'P'):expert[0]=='M'&&rawSS==(option==2?91:107);
}
static const char *apply(void){
 refresh();
 if(!eligible(option)||expert[0]!=prior||(option>=2&&beforeSS!=rawSS))
  return "Changed or unavailable. No request sent.";
 if(matches())return "Already selected. No request sent.";
 printf("%lldms confirmed request=%s\n",now()-start,target[option]);
 int ok=command(option);
#ifndef TEST_PIPE
 usleep(550000);
#endif
 refresh();
 int match=matches();
 printf("%lldms command ok=%d saved match=%d\n",now()-start,ok,match);
 return ok&&match?"Saved value matches. Verify on Samsung.":"Unconfirmed. Check Samsung before use.";
}
