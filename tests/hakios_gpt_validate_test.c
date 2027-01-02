#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "drivers/boot/hakios_gpt_validate.h"

static void put32(uint8_t *p, uint32_t v)
{
    p[0]=(uint8_t)v; p[1]=(uint8_t)(v>>8);
    p[2]=(uint8_t)(v>>16); p[3]=(uint8_t)(v>>24);
}
static void put64(uint8_t *p, uint64_t v)
{
    put32(p,(uint32_t)v); put32(p+4,(uint32_t)(v>>32));
}
static void build(uint8_t *h, uint8_t *e)
{
    memset(h,0,512); memset(e,0,256);
    memcpy(h,"EFI PART",8);
    put32(h+8,0x00010000); put32(h+12,92);
    put64(h+24,1); put64(h+32,9999);
    put64(h+40,34); put64(h+48,9900);
    put64(h+72,2); put32(h+80,2); put32(h+84,128);
    e[0]=1; e[16]=2; put64(e+32,40); put64(e+40,99);
    e[128]=3; e[144]=4; put64(e+160,100); put64(e+168,199);
    put32(h+88,hakios_gpt_crc32(e,256));
    put32(h+16,0);
    put32(h+16,hakios_gpt_crc32(h,92));
}
int main(void)
{
    uint8_t h[512], e[256];
    HAKIOS_GPT_LAYOUT layout;
    build(h,e);
    assert(hakios_gpt_validate(h,sizeof(h),e,sizeof(e),10000,&layout));
    assert(layout.first_lba==34 && layout.last_lba==9900);
    assert(layout.entry_count==2 && layout.entry_size==128);

    h[0]='X';
    assert(!hakios_gpt_validate(h,sizeof(h),e,sizeof(e),10000,&layout));
    build(h,e);
    e[200]^=1;
    assert(!hakios_gpt_validate(h,sizeof(h),e,sizeof(e),10000,&layout));
    build(h,e);
    put64(e+160,90);
    put64(e+168,120);
    put32(h+88,hakios_gpt_crc32(e,256));
    put32(h+16,0);
    put32(h+16,hakios_gpt_crc32(h,92));
    assert(!hakios_gpt_validate(h,sizeof(h),e,sizeof(e),10000,&layout));
    return 0;
}
