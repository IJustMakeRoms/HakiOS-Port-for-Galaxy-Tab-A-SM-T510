#include <assert.h>
#include "exynos7904_fts_input.h"
int main(void) {
 struct hakios_fts_contact c = {0};
 struct hakios_fts_input_sample s;
 c.touch_id=9; c.action=HAKIOS_FTS_ACTION_PRESS; c.x=1199; c.y=1919;
 assert(hakios_fts_make_input_sample(&c,&s));
 assert(s.type==HAKIOS_FTS_INPUT_DOWN && s.finger==9 && s.x==65535 && s.y==65535);
 c.action=HAKIOS_FTS_ACTION_MOVE; c.x=0; c.y=0;
 assert(hakios_fts_make_input_sample(&c,&s));
 assert(s.type==HAKIOS_FTS_INPUT_MOVE && s.x==0 && s.y==0);
 c.action=HAKIOS_FTS_ACTION_RELEASE;
 assert(hakios_fts_make_input_sample(&c,&s) && s.type==HAKIOS_FTS_INPUT_UP);
 c.action=0; assert(!hakios_fts_make_input_sample(&c,&s));
 c.touch_id=10; c.action=HAKIOS_FTS_ACTION_PRESS;
 assert(!hakios_fts_make_input_sample(&c,&s));
 assert(hakios_fts_scale_axis(600,1199)>32700 && hakios_fts_scale_axis(600,1199)<32800);
 return 0;
}
