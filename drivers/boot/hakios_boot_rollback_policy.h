#ifndef HAKIOS_BOOT_ROLLBACK_POLICY_H
#define HAKIOS_BOOT_ROLLBACK_POLICY_H

#include <stdbool.h>
#include <stdint.h>

/*
 * Pure rollback policy only. Platform code must supply a verified partition
 * map and backup metadata. This header performs no partition I/O.
 */
#define HAKIOS_BOOT_WATCHDOG_MIN_MS 30000u
#define HAKIOS_BOOT_WATCHDOG_DEFAULT_MS 40000u
#define HAKIOS_BOOT_WATCHDOG_MAX_MS 50000u

typedef enum {
    HAKIOS_FLASH_DENIED_BACKUP_UNVERIFIED = 0,
    HAKIOS_FLASH_DENIED_PARTITION_MAP_UNVERIFIED,
    HAKIOS_FLASH_DENIED_USERDATA_NOT_EXCLUDED,
    HAKIOS_FLASH_ALLOWED
} HAKIOS_FLASH_PERMISSION;

typedef enum {
    HAKIOS_ROLLBACK_NONE = 0,
    HAKIOS_ROLLBACK_PREVIOUS_OS
} HAKIOS_ROLLBACK_ACTION;

/*
 * Flash permission requires a verified complete backup, a verified device
 * partition map, and explicit proof that userdata is excluded from writes.
 */
static inline HAKIOS_FLASH_PERMISSION
hakios_flash_permission(bool backup_complete,
                        bool backup_verified,
                        bool partition_map_verified,
                        bool userdata_excluded)
{
    if (!backup_complete || !backup_verified)
        return HAKIOS_FLASH_DENIED_BACKUP_UNVERIFIED;
    if (!partition_map_verified)
        return HAKIOS_FLASH_DENIED_PARTITION_MAP_UNVERIFIED;
    if (!userdata_excluded)
        return HAKIOS_FLASH_DENIED_USERDATA_NOT_EXCLUDED;
    return HAKIOS_FLASH_ALLOWED;
}

static inline bool
hakios_boot_watchdog_valid(uint32_t timeout_ms)
{
    return timeout_ms >= HAKIOS_BOOT_WATCHDOG_MIN_MS &&
           timeout_ms <= HAKIOS_BOOT_WATCHDOG_MAX_MS;
}

/* Never request rollback unless all flash safety gates remain satisfied. */
static inline HAKIOS_ROLLBACK_ACTION
hakios_boot_failure_action(uint32_t elapsed_ms,
                           uint32_t timeout_ms,
                           bool boot_success_confirmed,
                           bool backup_verified,
                           bool partition_map_verified,
                           bool userdata_excluded)
{
    if (!hakios_boot_watchdog_valid(timeout_ms) ||
        elapsed_ms < timeout_ms ||
        boot_success_confirmed ||
        !backup_verified ||
        !partition_map_verified ||
        !userdata_excluded)
        return HAKIOS_ROLLBACK_NONE;

    return HAKIOS_ROLLBACK_PREVIOUS_OS;
}

#endif
