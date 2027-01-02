#ifndef HAKIOS_BOOT_RECOVERY_POLICY_H
#define HAKIOS_BOOT_RECOVERY_POLICY_H

#include <stdbool.h>
#include <stdint.h>

/*
 * Recovery selection policy. The platform loader must independently probe
 * installed recovery partitions/images and validate the selected image
 * before attempting a boot. This header performs no hardware or storage I/O.
 */
#define HAKIOS_RECOVERY_HOLD_MIN_MS  2000u
#define HAKIOS_RECOVERY_HOLD_MAX_MS 30000u

typedef enum {
    HAKIOS_RECOVERY_NONE = 0,
    HAKIOS_RECOVERY_TWRP,
    HAKIOS_RECOVERY_INSTALLED
} HAKIOS_RECOVERY_KIND;

/* TWRP is the preferred/default recovery when it is actually present. */
#define HAKIOS_RECOVERY_DEFAULT_PREFERENCE HAKIOS_RECOVERY_TWRP

static inline HAKIOS_RECOVERY_KIND
hakios_select_recovery(bool twrp_verified,
                       bool installed_recovery_verified)
{
    if (twrp_verified)
        return HAKIOS_RECOVERY_TWRP;
    if (installed_recovery_verified)
        return HAKIOS_RECOVERY_INSTALLED;
    return HAKIOS_RECOVERY_NONE;
}

static inline bool
hakios_should_boot_recovery(uint32_t power_hold_ms,
                            bool recovery_image_verified)
{
    return recovery_image_verified &&
           power_hold_ms >= HAKIOS_RECOVERY_HOLD_MIN_MS &&
           power_hold_ms <= HAKIOS_RECOVERY_HOLD_MAX_MS;
}

#endif
