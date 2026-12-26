/* SPDX-License-Identifier: MIT
 * Host-side tests for the mockable GICv2 CPU-interface transaction layer.
 */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "../drivers/scsc/exynos7904_gicv2_cpu_access.h"

struct fake_gic {
    uint32_t iar_value;
    uint32_t last_eoir;
    unsigned int reads;
    unsigned int writes;
};

static uint32_t
fake_read32(void *context, uint32_t offset)
{
    struct fake_gic *gic = context;
    assert(offset == HAKIOS_GICV2C_IAR);
    gic->reads++;
    return gic->iar_value;
}

static void
fake_write32(void *context, uint32_t offset, uint32_t value)
{
    struct fake_gic *gic = context;
    assert(offset == HAKIOS_GICV2C_EOIR);
    gic->writes++;
    gic->last_eoir = value;
}

int
main(void)
{
    struct fake_gic fake = { 0 };
    struct hakios_gicv2_cpu_io io = {
        &fake, 0x14u, fake_read32, fake_write32
    };
    struct hakios_gicv2_ack ack = { 0u, false };
    uint32_t intid = 0;

    /* SGI acknowledge keeps source CPU bits for the matching EOIR. */
    fake.iar_value = 0x00000c05u; /* INTID 5, source CPU 3 */
    assert(hakios_gicv2_cpu_acknowledge(&io, &ack, &intid));
    assert(intid == 5u);
    assert(fake.reads == 1u);
    assert(ack.outstanding);
    assert(!hakios_gicv2_cpu_acknowledge(&io, &ack, &intid));
    assert(fake.reads == 1u);
    assert(hakios_gicv2_cpu_complete(&io, &ack));
    assert(fake.writes == 1u);
    assert(fake.last_eoir == 0x00000c05u);
    assert(!ack.outstanding);

    /* Spurious IDs are reported but never completed with an EOIR write. */
    fake.iar_value = 1023u;
    assert(hakios_gicv2_cpu_acknowledge(&io, &ack, &intid));
    assert(intid == 1023u);
    assert(!ack.outstanding);
    assert(fake.writes == 1u);
    assert(!hakios_gicv2_cpu_complete(&io, &ack));

    /* Too-small regions and missing callbacks are rejected before access. */
    io.region_size = 0x10u;
    assert(!hakios_gicv2_cpu_acknowledge(&io, &ack, &intid));
    io.region_size = 0x14u;
    io.write32 = 0;
    assert(!hakios_gicv2_cpu_acknowledge(&io, &ack, &intid));
    assert(fake.reads == 2u);

    puts("gicv2 cpu access tests passed");
    return 0;
}
