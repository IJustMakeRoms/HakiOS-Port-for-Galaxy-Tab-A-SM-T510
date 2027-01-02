#include <assert.h>
#include <stdbool.h>
#include <stdint.h>

#include "drivers/boot/hakios_boot_rollback_policy.h"

int
main(void)
{
    assert(hakios_flash_permission(false, false, false, false) ==
           HAKIOS_FLASH_DENIED_BACKUP_UNVERIFIED);
    assert(hakios_flash_permission(true, false, true, true) ==
           HAKIOS_FLASH_DENIED_BACKUP_UNVERIFIED);
    assert(hakios_flash_permission(true, true, false, true) ==
           HAKIOS_FLASH_DENIED_PARTITION_MAP_UNVERIFIED);
    assert(hakios_flash_permission(true, true, true, false) ==
           HAKIOS_FLASH_DENIED_USERDATA_NOT_EXCLUDED);
    assert(hakios_flash_permission(true, true, true, true) ==
           HAKIOS_FLASH_ALLOWED);

    assert(!hakios_boot_watchdog_valid(29999u));
    assert(hakios_boot_watchdog_valid(30000u));
    assert(hakios_boot_watchdog_valid(40000u));
    assert(hakios_boot_watchdog_valid(50000u));
    assert(!hakios_boot_watchdog_valid(50001u));

    assert(hakios_boot_failure_action(39999u, 40000u, false, true, true, true) ==
           HAKIOS_ROLLBACK_NONE);
    assert(hakios_boot_failure_action(40000u, 40000u, false, true, true, true) ==
           HAKIOS_ROLLBACK_PREVIOUS_OS);
    assert(hakios_boot_failure_action(50000u, 40000u, false, true, true, true) ==
           HAKIOS_ROLLBACK_PREVIOUS_OS);
    assert(hakios_boot_failure_action(50000u, 40000u, true, true, true, true) ==
           HAKIOS_ROLLBACK_NONE);
    assert(hakios_boot_failure_action(50000u, 40000u, false, false, true, true) ==
           HAKIOS_ROLLBACK_NONE);
    assert(hakios_boot_failure_action(50000u, 40000u, false, true, false, true) ==
           HAKIOS_ROLLBACK_NONE);
    assert(hakios_boot_failure_action(50000u, 40000u, false, true, true, false) ==
           HAKIOS_ROLLBACK_NONE);
    assert(hakios_boot_failure_action(50000u, 20000u, false, true, true, true) ==
           HAKIOS_ROLLBACK_NONE);
    return 0;
}
