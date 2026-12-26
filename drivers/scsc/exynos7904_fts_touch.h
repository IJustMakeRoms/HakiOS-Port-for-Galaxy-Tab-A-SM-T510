#ifndef HAKIOS_EXYNOS7904_FTS_TOUCH_H
#define HAKIOS_EXYNOS7904_FTS_TOUCH_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#define HAKIOS_FTS_EVENT_BYTES 8u
#define HAKIOS_FTS_MAX_CONTACTS 10u
enum hakios_fts_action { HAKIOS_FTS_ACTION_NONE=0, HAKIOS_FTS_ACTION_PRESS=1, HAKIOS_FTS_ACTION_MOVE=2, HAKIOS_FTS_ACTION_RELEASE=3 };
struct hakios_fts_contact {
    uint8_t event_id, touch_id, action;
    uint16_t x, y;
    uint8_t major, minor, pressure, touch_type, remaining_events;
};
/* Decode one vendor FTS coordinate record. No I2C or input reporting. */
static inline bool hakios_fts_decode_coordinate(const uint8_t *data, size_t length,
                                                 struct hakios_fts_contact *out)
{
    uint8_t action, touch_id;
    if (data == NULL || out == NULL || length < HAKIOS_FTS_EVENT_BYTES) return false;
    touch_id = (uint8_t)((data[0] >> 2) & 0x0fu);
    action = (uint8_t)(data[0] >> 6);
    if (touch_id >= HAKIOS_FTS_MAX_CONTACTS ||
        action < HAKIOS_FTS_ACTION_PRESS || action > HAKIOS_FTS_ACTION_RELEASE) return false;
    out->event_id = (uint8_t)(data[0] & 0x03u);
    out->touch_id = touch_id;
    out->action = action;
    out->x = (uint16_t)(((uint16_t)data[1] << 4) | (data[3] >> 4));
    out->y = (uint16_t)(((uint16_t)data[2] << 4) | (data[3] & 0x0fu));
    out->major = data[4]; out->minor = data[5];
    out->pressure = (uint8_t)(data[6] & 0x3fu);
    out->touch_type = (uint8_t)(((data[6] >> 6) << 2) | (data[7] & 0x03u));
    out->remaining_events = (uint8_t)(data[7] >> 2);
    return true;
}
#endif
