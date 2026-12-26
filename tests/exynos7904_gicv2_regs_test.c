/* SPDX-License-Identifier: MIT */
#include <assert.h>
#include <stdint.h>
#include "../drivers/scsc/exynos7904_gicv2_regs.h"

int main(void)
{
    uint32_t offset = 0, mask = 0, shift = 0, edge = 0;

    assert(hakios_gicv2_spi_valid(32, 159));
    assert(hakios_gicv2_spi_valid(89, 159));
    assert(!hakios_gicv2_spi_valid(31, 159));
    assert(!hakios_gicv2_spi_valid(160, 159));
    assert(!hakios_gicv2_spi_valid(1020, 1019));

    assert(hakios_gicv2_spi_bank(89, 159, HAKIOS_GICV2D_ISENABLER,
                                  &offset, &mask));
    assert(offset == HAKIOS_GICV2D_ISENABLER + 2u * 4u);
    assert(mask == (1u << 25));
    assert(hakios_gicv2_spi_bank(89, 159, HAKIOS_GICV2D_ICENABLER,
                                  &offset, &mask));
    assert(offset == HAKIOS_GICV2D_ICENABLER + 8u);
    assert(mask == (1u << 25));

    assert(hakios_gicv2_spi_priority(89, 159, &offset, &shift));
    assert(offset == HAKIOS_GICV2D_IPRIORITYR + 88u);
    assert(shift == 8u);

    assert(hakios_gicv2_spi_target(89, 159, &offset, &shift));
    assert(offset == HAKIOS_GICV2D_ITARGETSR + 88u);
    assert(shift == 8u);

    assert(hakios_gicv2_spi_config(89, 159, &offset, &edge));
    assert(offset == HAKIOS_GICV2D_ICFGR + 20u);
    assert(edge == (1u << 19));

    assert(!hakios_gicv2_spi_bank(89, 159, 0, 0, &mask));
    assert(!hakios_gicv2_spi_priority(89, 159, &offset, 0));
    assert(!hakios_gicv2_spi_target(89, 159, 0, &shift));
    assert(!hakios_gicv2_spi_config(89, 159, &offset, 0));
    return 0;
}
