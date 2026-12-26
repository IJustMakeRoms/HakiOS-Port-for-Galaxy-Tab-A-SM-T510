#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "drivers/scsc/exynos7904_gicv2_dist_probe.h"

struct fake_dist {
    uint32_t typer;
    unsigned reads;
    uint32_t last_offset;
};

static uint32_t
fake_read32(void *context, uint32_t offset)
{
    struct fake_dist *fake = context;
    fake->reads++;
    fake->last_offset = offset;
    return fake->typer;
}

int
main(void)
{
    struct fake_dist fake = {0};
    struct hakios_gicv2_dist_read_io io = {
        &fake, 8u, fake_read32
    };
    struct hakios_gicv2_dist_info info;

    assert(hakios_gicv2_dist_region_valid(&io));
    assert(hakios_gicv2_dist_read_info(&io, &info));
    assert(fake.reads == 1u);
    assert(fake.last_offset == HAKIOS_GICV2D_TYPER);
    assert(info.raw_typer == 0u);
    assert(info.max_intid == 31u);
    assert(info.spi_count == 0u);
    assert(info.cpu_interface_count == 1u);

    fake.typer = 3u | (1u << HAKIOS_GICV2D_TYPER_CPUNUM_SHIFT);
    assert(hakios_gicv2_dist_read_info(&io, &info));
    assert(info.max_intid == 127u);
    assert(info.spi_count == 96u);
    assert(info.cpu_interface_count == 2u);

    fake.typer = 31u | (7u << HAKIOS_GICV2D_TYPER_CPUNUM_SHIFT);
    assert(hakios_gicv2_dist_read_info(&io, &info));
    assert(info.max_intid == 1023u);
    assert(info.spi_count == 992u);
    assert(info.cpu_interface_count == 8u);

    io.region_size = 7u;
    assert(!hakios_gicv2_dist_region_valid(&io));
    assert(!hakios_gicv2_dist_read_info(&io, &info));
    assert(!hakios_gicv2_dist_read_info(0, &info));
    assert(!hakios_gicv2_dist_read_info(&io, 0));

    io.region_size = 8u;
    io.read32 = 0;
    assert(!hakios_gicv2_dist_region_valid(&io));

    puts("exynos7904_gicv2_dist_probe_test: PASS");
    return 0;
}
