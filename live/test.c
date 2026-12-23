#include "meter.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>
static nx_meter m;
static uint8_t buf[800*480];
static void run(unsigned black, unsigned white) {
    assert(nx_measure(&m,buf,sizeof buf,800,40,black,white,95)==0);
}
int main(void) {
    memset(buf,255,sizeof buf);
    for(unsigned i=0;i<480;i++) memset(buf+i*800+40,0,720);
    run(0,255);
    assert(!m.marked && m.hist[0]==345600 && m.wave[63][179]==1920);
    buf[40]=242; buf[41]=243; buf[759]=255;
    run(0,255);
    assert(m.marked==2 && m.stripes[0][0]==64 && m.wave[0][179]==1);
    buf[40]=224; buf[41]=225;
    run(16,235);
    assert(m.marked==2 && m.stripes[0][0]==64);
    memset(buf,255,sizeof buf);
    run(0,255);
    assert(m.marked==345600 && m.wave[0][0]==1920 && m.stripes[0][0]==240);
    memset(buf,0,sizeof buf);
    run(0,255);
    assert(!m.marked && !m.stripes[0][0] && !m.wave[0][0]);
    assert(nx_measure(&m,buf,sizeof buf-1,800,40,0,255,95)==-1 && !m.hist[0]);
    assert(nx_measure(&m,buf,sizeof buf,800,81,0,255,95)==-1);
    assert(nx_measure(&m,buf,sizeof buf,0,0,0,255,95)==-1);
    puts("PASS");
}
