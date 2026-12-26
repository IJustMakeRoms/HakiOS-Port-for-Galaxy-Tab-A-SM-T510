#ifndef HAKIOS_EXYNOS7904_FTS_INPUT_H
#define HAKIOS_EXYNOS7904_FTS_INPUT_H
#include <stdbool.h>
#include <stdint.h>
#include "exynos7904_fts_touch.h"
#define HAKIOS_FTS_PANEL_MAX_X 1199u
#define HAKIOS_FTS_PANEL_MAX_Y 1919u
#define HAKIOS_FTS_INPUT_DOWN 1u
#define HAKIOS_FTS_INPUT_MOVE 2u
#define HAKIOS_FTS_INPUT_UP 3u
struct hakios_fts_input_sample {
    uint32_t type;
    uint32_t finger;
    uint32_t x;
    uint32_t y;
};
/* Scale native panel coordinates to HakiOS's 0..65535 display coordinate space. */
static inline uint32_t hakios_fts_scale_axis(uint16_t value, uint32_t maximum)
{
    if (maximum == 0u) return 0u;
    if (value >= maximum) return 65535u;
    return (uint32_t)(((uint64_t)value * 65535u + maximum / 2u) / maximum);
}
/* Convert a decoded FTS contact to a HakiOS touch sample. Call in thread context:
 * hakios_touch_post() is explicitly not an interrupt-context API.
 */
static inline bool hakios_fts_make_input_sample(const struct hakios_fts_contact *contact,
                                                 struct hakios_fts_input_sample *sample)
{
    if (contact == 0 || sample == 0 || contact->touch_id >= HAKIOS_FTS_MAX_CONTACTS)
        return false;
    switch (contact->action) {
    case HAKIOS_FTS_ACTION_PRESS: sample->type = HAKIOS_FTS_INPUT_DOWN; break;
    case HAKIOS_FTS_ACTION_MOVE: sample->type = HAKIOS_FTS_INPUT_MOVE; break;
    case HAKIOS_FTS_ACTION_RELEASE: sample->type = HAKIOS_FTS_INPUT_UP; break;
    default: return false;
    }
    sample->finger = contact->touch_id;
    sample->x = hakios_fts_scale_axis(contact->x, HAKIOS_FTS_PANEL_MAX_X);
    sample->y = hakios_fts_scale_axis(contact->y, HAKIOS_FTS_PANEL_MAX_Y);
    return true;
}
#endif
