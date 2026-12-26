#include <assert.h>
#include <stdint.h>
#include <string.h>
#include "exynos7904_fts_fifo.h"
struct fixture { uint8_t raw[8]; unsigned reads, posts; uint8_t reg; uint32_t type,finger,x,y; int rc; };
static int read_event(void *p,uint8_t reg,uint8_t *data,uint32_t n) {
 struct fixture *f=p; f->reads++; f->reg=reg; if(f->rc) return f->rc;
 assert(n==8); memcpy(data,f->raw,8); return 0;
}
static void post(void *p,uint32_t type,uint32_t finger,uint32_t x,uint32_t y) {
 struct fixture *f=p; f->posts++; f->type=type; f->finger=finger; f->x=x; f->y=y;
}
int main(void) {
 struct fixture f={0};
 f.raw[0]=(uint8_t)((2u<<2)|(HAKIOS_FTS_ACTION_PRESS<<6));
 f.raw[1]=0x12; f.raw[2]=0x34; f.raw[3]=0xA5;
 assert(hakios_fts_fifo_read_one(read_event,post,&f)==0);
 assert(f.reads==1 && f.posts==1 && f.reg==0x60);
 assert(f.type==HAKIOS_FTS_INPUT_DOWN && f.finger==2);
 assert(f.x==((uint32_t)0x12A*65535u+599u)/1199u);
 assert(f.y==((uint32_t)0x345*65535u+959u)/1919u);
 f.raw[0]=0x01; assert(hakios_fts_fifo_read_one(read_event,post,&f)==1 && f.posts==1);
 f.rc=-7; assert(hakios_fts_fifo_read_one(read_event,post,&f)==-7 && f.posts==1);
 assert(hakios_fts_fifo_read_one(0,post,&f)==-1);
 assert(hakios_fts_fifo_read_one(read_event,0,&f)==-1);
 return 0;
}
