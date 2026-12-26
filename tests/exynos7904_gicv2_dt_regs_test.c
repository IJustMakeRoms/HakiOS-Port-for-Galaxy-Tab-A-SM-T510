#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "drivers/scsc/exynos7904_gicv2_dt_regs.h"

int
main(void)
{
    struct hakios_gicv2_dt_regions out = {0};
    const uint32_t one_cell[] = {
        0x10481000u, 0x1000u,
        0x10482000u, 0x2000u
    };
    const uint32_t two_cell[] = {
        0x00000001u, 0x04810000u, 0x00000000u, 0x00001000u,
        0x00000001u, 0x04820000u, 0x00000000u, 0x00002000u
    };
    const uint32_t with_optional_regions[] = {
        0x10481000u, 0x1000u,
        0x10482000u, 0x2000u,
        0x10483000u, 0x1000u
    };
    const uint32_t zero_size[] = {
        0x1000u, 0u, 0x2000u, 0x1000u
    };
    const uint32_t overflow[] = {
        0xffffffffu, 0xffffffffu, 0u, 1u,
        0u, 0x00002000u, 0u, 0x00001000u
    };
    const uint32_t truncated[] = {0x1000u, 0x1000u, 0x2000u};

    assert(hakios_gicv2_dt_parse_reg(one_cell, 4u, 1u, 1u, &out));
    assert(out.distributor.base == UINT64_C(0x10481000));
    assert(out.distributor.size == UINT64_C(0x1000));
    assert(out.cpu_interface.base == UINT64_C(0x10482000));
    assert(out.cpu_interface.size == UINT64_C(0x2000));

    assert(hakios_gicv2_dt_parse_reg(two_cell, 8u, 2u, 2u, &out));
    assert(out.distributor.base == UINT64_C(0x104810000));
    assert(out.distributor.size == UINT64_C(0x1000));
    assert(out.cpu_interface.base == UINT64_C(0x104820000));
    assert(out.cpu_interface.size == UINT64_C(0x2000));

    assert(hakios_gicv2_dt_parse_reg(with_optional_regions, 6u,
                                     1u, 1u, &out));
    assert(!hakios_gicv2_dt_parse_reg(zero_size, 4u, 1u, 1u, &out));
    assert(!hakios_gicv2_dt_parse_reg(overflow, 8u, 2u, 2u, &out));
    assert(!hakios_gicv2_dt_parse_reg(truncated, 3u, 1u, 1u, &out));
    assert(!hakios_gicv2_dt_parse_reg(one_cell, 4u, 0u, 1u, &out));
    assert(!hakios_gicv2_dt_parse_reg(one_cell, 4u, 3u, 1u, &out));
    assert(!hakios_gicv2_dt_parse_reg(one_cell, 4u, 1u, 0u, &out));
    assert(!hakios_gicv2_dt_parse_reg(one_cell, 4u, 1u, 1u, 0));
    assert(!hakios_gicv2_dt_parse_reg(0, 4u, 1u, 1u, &out));

    puts("exynos7904_gicv2_dt_regs_test: PASS");
    return 0;
}
