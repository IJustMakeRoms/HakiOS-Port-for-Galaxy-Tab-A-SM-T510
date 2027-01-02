#include <assert.h>
#include <stdbool.h>
#include <stdint.h>

#include "drivers/boot/hakios_boot_recovery_policy.h"

int
main(void)
{
    assert(HAKIOS_RECOVERY_DEFAULT_PREFERENCE == HAKIOS_RECOVERY_TWRP);

    /* Prefer TWRP when present, otherwise use the installed recovery. */
    assert(hakios_select_recovery(true, true) == HAKIOS_RECOVERY_TWRP);
    assert(hakios_select_recovery(true, false) == HAKIOS_RECOVERY_TWRP);
    assert(hakios_select_recovery(false, true) == HAKIOS_RECOVERY_INSTALLED);
    assert(hakios_select_recovery(false, false) == HAKIOS_RECOVERY_NONE);

    assert(!hakios_should_boot_recovery(1999u, true));
    assert(hakios_should_boot_recovery(2000u, true));
    assert(hakios_should_boot_recovery(15000u, true));
    assert(hakios_should_boot_recovery(30000u, true));
    assert(!hakios_should_boot_recovery(30001u, true));
    assert(!hakios_should_boot_recovery(5000u, false));
    return 0;
}
