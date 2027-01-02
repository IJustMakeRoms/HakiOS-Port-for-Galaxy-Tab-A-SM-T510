#ifndef HAKIOS_BOOT_ROLLBACK_POLICY_H
#define HAKIOS_BOOT_ROLLBACK_POLICY_H

#include <stdbool.h>
#include <stdint.h>

/*
 * Pure rollback policy only. Platform code must provide a verified,
 * restorable OS backup and a trustworthy boot-success signal. This header
 * performs no partition I/O and never authorizes writes to userdata.
 */
#define HAKIOS_BOOT_WATCHDOG_MIN_MS 30000u
#define HAKIOS_BOOT_WATCHDOG_DEFAULT_MS 40000u
#define HAKIOS_BOOT_WATCHDOG_MAX_MS 50000u

typedef enum {
    HAKIOS_FLASH_DENIED_BACKUP_UNVERIFIED = 0,
    HAKIOS_FLASH_ALLOWED
} HAKIOS_FLASH_PERMISSION;

typedef enum {
    HAKIOS_ROLLBACK_NONE = 0,
    HAKIOS_ROLLBACK_PREVIOUS_OS
} HAKIOS_ROLLBACK_ACTION;

/* Flashing is permitted only after a complete backup has been verified. */
static inline HAKIOS_FLASH_PERMISSION
hakios_flash_permission(bool backup_complete, bool backup_verified)
{
    return backup_complete && backup_verified
        ? HAKIOS_FLASH_ALLOWED
        : HAKIOS_FLASH_DENIED_BACKUP_UNVERIFIED;
}

/* Invalid watchdog values are rejected instead of silently adjusted. */
static inline bool
hakios_boot_watchdog_valid(uint32_t timeout_ms)
{
    return timeout_ms >= HAKIOS_BOOT_WATCHDOG_MIN_MS &&
           timeout_ms <= HAKIOS_BOOT_WATCHDOG_MAX_MS;
}

/*
 * Restore the previous OS only after timeout, only when boot success was
 * never confirmed, and only when the backup remains verified/restorable.
 * The platform rollback implementation must exclude userdata explicitly.
 */
static inline HAKIOS_ROLLBACK_ACTION
hakios_boot_failure_action(uint32_t elapsed_ms,
                           uint32_t timeout_ms,
                           bool boot_success_confirmed,
                           bool backup_verified)
{
    if (!hakios_boot_watchdog_valid(timeout_ms) ||
        elapsed_ms < timeout_ms ||
        boot_success_confirmed ||
        !backup_verified)
        return HAKIOS_ROLLBACK_NONE;

    return HAKIOS_ROLLBACK_PREVIOUS_OS;
}

#endif
