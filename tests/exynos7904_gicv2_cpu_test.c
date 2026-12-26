/* SPDX-License-Identifier: MIT */
#include <assert.h>
#include <stdint.h>
#include "../drivers/scsc/exynos7904_gicv2_cpu.h"

int main(void)
{
    uint32_t value = 0;

    /* INTID 89, source CPU 3, and additional acknowledge bits. */
    assert(hakios_gicv2_iar_intid(0x1c59u) == 89u);
    assert(hakios_gicv2_iar_source_cpu(0x1c59u) == 3u);
    assert(hakios_gicv2_eoir_token(0x1c59u) == 0x1c59u);

    assert(!hakios_gicv2_iar_is_spurious(1019u));
    assert(hakios_gicv2_iar_is_spurious(1020u));
    assert(hakios_gicv2_iar_is_spurious(1023u));

    /* SGI 1 to CPU interfaces 0 and 2. */
    assert(hakios_gicv2_sgir_value(1u, 0x05u, 0u, &value));
    assert(value == 0x00000005u + 1u);

    /* SGI 0 broadcast to all other CPUs. */
    assert(hakios_gicv2_sgir_value(0u, 0u, 1u, &value));
    assert(value == (1u << 24));

    assert(!hakios_gicv2_sgir_value(16u, 1u, 0u, &value));
    assert(!hakios_gicv2_sgir_value(1u, 1u, 1u, &value));
    assert(!hakios_gicv2_sgir_value(1u, 0u, 3u, &value));
    assert(!hakios_gicv2_sgir_value(1u, 0u, 0u, 0));
    return 0;
}
