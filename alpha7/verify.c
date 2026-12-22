#include <stdio.h>
#include <string.h>
#include <stdint.h>
typedef uint32_t U;
#include "media.h"
#include "settings.h"
int main(int argc,char **argv){
 if(argc!=2)return 2;
 preferences(stdin);
 scan(argv[1]);
 printf("%s | %s | %s | %s | %s | %s | %s\n",clip,rate,sizeText,expert,shutter,iso,wb);
}
