#ifndef HAKIOS_EXYNOS7904_FTS_FIFO_H
#define HAKIOS_EXYNOS7904_FTS_FIFO_H
#include <stdbool.h>
#include <stdint.h>
#include "exynos7904_fts_input.h"
#define HAKIOS_FTS_READ_ONE_EVENT 0x60u
#define HAKIOS_FTS_EVENT_COORDINATE 0u
#define HAKIOS_FTS_FIFO_MAX_EVENTS 32u
typedef int (*hakios_fts_read_fn)(void *context, uint8_t reg, uint8_t *data, uint32_t length);
typedef void (*hakios_fts_post_fn)(void *context, uint32_t type, uint32_t finger,
                                   uint32_t x, uint32_t y);
/* Read exactly one 8-byte FIFO record and publish coordinate events.
 * Returns 0 for a consumed coordinate, 1 for a non-coordinate record,
 * and a negative transport/validation error otherwise.
 * Must run in thread context, never directly from the GPIO ISR.
 */
static inline int hakios_fts_fifo_read_one(hakios_fts_read_fn read_fn,
                                           hakios_fts_post_fn post_fn,
                                           void *context)
{
    uint8_t raw[HAKIOS_FTS_EVENT_BYTES];
    struct hakios_fts_contact contact;
    struct hakios_fts_input_sample sample;
    int rc;
    if (read_fn == 0 || post_fn == 0) return -1;
    rc = read_fn(context, HAKIOS_FTS_READ_ONE_EVENT, raw, HAKIOS_FTS_EVENT_BYTES);
    if (rc != 0) return rc < 0 ? rc : -2;
    if ((raw[0] & 0x03u) != HAKIOS_FTS_EVENT_COORDINATE) return 1;
    if (!hakios_fts_decode_coordinate(raw, sizeof(raw), &contact)) return -3;
    if (!hakios_fts_make_input_sample(&contact, &sample)) return -4;
    post_fn(context, sample.type, sample.finger, sample.x, sample.y);
    return 0;
}
#endif
