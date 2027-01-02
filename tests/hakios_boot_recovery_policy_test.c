#include <assert.h>
#include <stdbool.h>
#include <stdint.h>

#include "drivers/boot/hakios_boot_recovery_policy.h"

int
main(void)
{
    assert(!hakios_should_boot_recovery(1999u, true));
    assert(hakios_should_boot_recovery(2000u, true));
    assert(hakios_should_boot_recovery(2001u, true));
    assert(hakios_should_boot_recovery(15000u, true));
    assert(hakios_should_boot_recovery(29999u, true));
    assert(hakios_should_boot_recovery(30000u, true));
    assert(!hakios_should_boot_recovery(30001u, true));

    /* Never select an unverified/missing recovery image. */
    assert(!hakios_should_boot_recovery(5000u, false));
    assert(!hakios_should_boot_recovery(2000u, false));
    assert(!hakios_should_boot_recovery(30000u, false));
    return 0;
}
