#include <assert.h>
#include <stdbool.h>

#include "drivers/boot/hakios_adb_reboot_policy.h"

int
main(void)
{
    assert(hakios_adb_parse_reboot_service(NULL) ==
           HAKIOS_ADB_REBOOT_INVALID);
    assert(hakios_adb_parse_reboot_service("reboot:") ==
           HAKIOS_ADB_REBOOT_SYSTEM);
    assert(hakios_adb_parse_reboot_service("reboot:recovery") ==
           HAKIOS_ADB_REBOOT_RECOVERY);
    assert(hakios_adb_parse_reboot_service("reboot:bootloader") ==
           HAKIOS_ADB_REBOOT_BOOTLOADER);
    assert(hakios_adb_parse_reboot_service("reboot:download") ==
           HAKIOS_ADB_REBOOT_INVALID);
    assert(hakios_adb_parse_reboot_service("shell:reboot recovery") ==
           HAKIOS_ADB_REBOOT_INVALID);
    assert(hakios_adb_parse_reboot_service("reboot:recovery;rm -rf /") ==
           HAKIOS_ADB_REBOOT_INVALID);

    assert(hakios_adb_reboot_target_allowed(
        HAKIOS_ADB_REBOOT_SYSTEM, false, false));
    assert(!hakios_adb_reboot_target_allowed(
        HAKIOS_ADB_REBOOT_RECOVERY, false, true));
    assert(hakios_adb_reboot_target_allowed(
        HAKIOS_ADB_REBOOT_RECOVERY, true, false));
    assert(!hakios_adb_reboot_target_allowed(
        HAKIOS_ADB_REBOOT_BOOTLOADER, true, false));
    assert(hakios_adb_reboot_target_allowed(
        HAKIOS_ADB_REBOOT_BOOTLOADER, false, true));
    assert(!hakios_adb_reboot_target_allowed(
        HAKIOS_ADB_REBOOT_INVALID, true, true));
    return 0;
}
