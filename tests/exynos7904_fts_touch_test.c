#include <assert.h>
#include <stdint.h>
#include "exynos7904_fts_touch.h"
int main(void) {
 struct hakios_fts_contact c;
 const uint8_t p[8]={(uint8_t)((3u<<2)|(HAKIOS_FTS_ACTION_PRESS<<6)),0x12,0x34,0xA5,0x20,0x18,0xC7,0x09};
 uint8_t bad_id[8]={(uint8_t)((10u<<2)|(1u<<6)),0,0,0,0,0,0,0};
 uint8_t bad_action[8]={(uint8_t)(3u<<2),0,0,0,0,0,0,0};
 assert(hakios_fts_decode_coordinate(p,sizeof(p),&c));
 assert(c.event_id==0 && c.touch_id==3 && c.action==HAKIOS_FTS_ACTION_PRESS);
 assert(c.x==0x12A && c.y==0x345);
 assert(c.major==0x20 && c.minor==0x18 && c.pressure==7);
 assert(c.touch_type==13 && c.remaining_events==2);
 assert(!hakios_fts_decode_coordinate(p,7,&c));
 assert(!hakios_fts_decode_coordinate(0,sizeof(p),&c));
 assert(!hakios_fts_decode_coordinate(p,sizeof(p),0));
 assert(!hakios_fts_decode_coordinate(bad_id,sizeof(bad_id),&c));
 assert(!hakios_fts_decode_coordinate(bad_action,sizeof(bad_action),&c));
 return 0;
}
