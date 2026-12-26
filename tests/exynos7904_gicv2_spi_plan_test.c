/* SPDX-License-Identifier: MIT */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "../drivers/scsc/exynos7904_gicv2_spi_plan.h"

int main(void)
{
    struct hakios_gicv2_spi_plan p;

    assert(hakios_gicv2_spi_make_plan(57u, 1019u, 0x04u, 0xa0u,
                                      true, &p));
    assert(p.disable_offset == HAKIOS_GICV2D_ICENABLER + 4u);
    assert(p.disable_mask == (1u << 25));
    assert(p.priority_offset == HAKIOS_GICV2D_IPRIORITYR + 56u);
    assert(p.priority_mask == 0x0000ff00u);
    assert(p.priority_value == 0x0000a000u);
    assert(p.target_offset == HAKIOS_GICV2D_ITARGETSR + 56u);
    assert(p.target_mask == 0x0000ff00u);
    assert(p.target_value == 0x00000400u);
    assert(p.config_offset == HAKIOS_GICV2D_ICFGR + 12u);
    assert(p.config_mask == (1u << 19));
    assert(p.config_value == (1u << 19));
    assert(p.enable_offset == HAKIOS_GICV2D_ISENABLER + 4u);
    assert(p.enable_mask == (1u << 25));

    assert(hakios_gicv2_spi_make_plan(318u, 1019u, 0x01u, 0x80u,
                                      false, &p));
    assert(p.config_value == 0u);
    assert(p.target_value == 0x00010000u);

    assert(!hakios_gicv2_spi_make_plan(31u, 1019u, 1u, 0x80u,
                                       false, &p));
    assert(!hakios_gicv2_spi_make_plan(1020u, 1019u, 1u, 0x80u,
                                       false, &p));
    assert(!hakios_gicv2_spi_make_plan(57u, 56u, 1u, 0x80u,
                                       false, &p));
    assert(!hakios_gicv2_spi_make_plan(57u, 1019u, 0u, 0x80u,
                                       false, &p));
    assert(!hakios_gicv2_spi_make_plan(57u, 1019u, 1u, 0x80u,
                                       false, 0));

    puts("gicv2 spi plan tests passed");
    return 0;
}
