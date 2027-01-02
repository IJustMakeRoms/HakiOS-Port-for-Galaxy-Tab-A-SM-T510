#ifndef HAKIOS_ADB_REBOOT_POLICY_H
#define HAKIOS_ADB_REBOOT_POLICY_H

#include <stdbool.h>
#include <string.h>

/*
 * Strict allow-list for early-boot ADB reboot requests.
 * This parses requests only: USB transport, authentication, reboot execution,
 * and verified recovery/bootloader handoff must be implemented separately.
 * Never pass arbitrary ADB service strings to a shell.
 */
typedef enum {
    HAKIOS_ADB_REBOOT_INVALID = 0,
    HAKIOS_ADB_REBOOT_SYSTEM,
    HAKIOS_ADB_REBOOT_RECOVERY,
    HAKIOS_ADB_REBOOT_BOOTLOADER
} HAKIOS_ADB_REBOOT_TARGET;

static inline HAKIOS_ADB_REBOOT_TARGET
hakios_adb_parse_reboot_service(const char *service)
{
    if (service == NULL)
        return HAKIOS_ADB_REBOOT_INVALID;
    if (strcmp(service, "reboot:") == 0)
        return HAKIOS_ADB_REBOOT_SYSTEM;
    if (strcmp(service, "reboot:recovery") == 0)
        return HAKIOS_ADB_REBOOT_RECOVERY;
    if (strcmp(service, "reboot:bootloader") == 0)
        return HAKIOS_ADB_REBOOT_BOOTLOADER;
    return HAKIOS_ADB_REBOOT_INVALID;
}

/* Recovery is allowed only after the platform verifies its image. */
static inline bool
hakios_adb_reboot_target_allowed(HAKIOS_ADB_REBOOT_TARGET target,
                                 bool recovery_image_verified,
                                 bool bootloader_path_verified)
{
    switch (target) {
    case HAKIOS_ADB_REBOOT_SYSTEM:
        return true;
    case HAKIOS_ADB_REBOOT_RECOVERY:
        return recovery_image_verified;
    case HAKIOS_ADB_REBOOT_BOOTLOADER:
        return bootloader_path_verified;
    case HAKIOS_ADB_REBOOT_INVALID:
    default:
        return false;
    }
}

#endif
