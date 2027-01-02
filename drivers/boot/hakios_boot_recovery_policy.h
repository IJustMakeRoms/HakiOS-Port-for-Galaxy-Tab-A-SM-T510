#ifndef HAKIOS_BOOT_RECOVERY_POLICY_H
#define HAKIOS_BOOT_RECOVERY_POLICY_H

#include <stdbool.h>
#include <stdint.h>

/*
 * Pure boot-selection policy for the SM-T510 recovery shortcut.
 *
 * The caller must supply a duration measured by a real early-boot
 * power-key driver. Recovery is selected only when a verified recovery
 * image is available. This helper does not read GPIOs, load images, or
 * modify storage.
 */
#define HAKIOS_RECOVERY_HOLD_MIN_MS  2000u
#define HAKIOS_RECOVERY_HOLD_MAX_MS 30000u

static inline bool
hakios_should_boot_recovery(uint32_t power_hold_ms,
                            bool recovery_image_verified)
{
    return recovery_image_verified &&
           power_hold_ms >= HAKIOS_RECOVERY_HOLD_MIN_MS &&
           power_hold_ms <= HAKIOS_RECOVERY_HOLD_MAX_MS;
}

#endif
