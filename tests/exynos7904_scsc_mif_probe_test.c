#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "drivers/scsc/exynos7904_scsc_mif_probe.h"

struct fake_window {
    uint32_t mif_init;
    uint32_t version;
    unsigned reads;
    bool fail;
};

static bool
fake_read(void *context, uint32_t offset, uint32_t *value)
{
    struct fake_window *window = (struct fake_window *)context;

    if (window == 0 || value == 0 || window->fail)
        return false;

    ++window->reads;
    if (offset == HAKIOS_SCSC_MIF_REG_MIF_INIT)
        *value = window->mif_init;
    else if (offset == HAKIOS_SCSC_MIF_REG_IS_VERSION)
        *value = window->version;
    else
        return false;
    return true;
}

int
main(void)
{
    struct hakios_scsc_mif_resources resources = {
        .r4_mailbox = { UINT64_C(0x120c0000), 0x180u },
        .m4_mailbox = { UINT64_C(0x120e0000), 0x180u },
        .wlbt_shared_memory = { UINT64_C(0xe9000000), 0x400000u },
        .pmu = { UINT64_C(0x11c80000), 0x10000u },
        .irq_mbox = 89u,
        .irq_alive = 53u,
        .irq_wdog = 318u
    };
    struct fake_window r4 = { 0x11u, 0x22u, 0u, false };
    struct fake_window m4 = { 0x33u, 0x44u, 0u, false };
    struct hakios_scsc_mif_probe_result result = { 0u, 0u, 0u, 0u };
    struct hakios_scsc_mif_probe_result before;

    assert(hakios_scsc_mif_resources_valid(&resources));
    assert(hakios_scsc_mif_read_probe(&resources, fake_read, &r4,
                                      fake_read, &m4, &result));
    assert(result.r4_mif_init == 0x11u);
    assert(result.r4_version == 0x22u);
    assert(result.m4_mif_init == 0x33u);
    assert(result.m4_version == 0x44u);
    assert(r4.reads == 2u && m4.reads == 2u);

    before = result;
    m4.fail = true;
    assert(!hakios_scsc_mif_read_probe(&resources, fake_read, &r4,
                                       fake_read, &m4, &result));
    assert(memcmp(&result, &before, sizeof(result)) == 0);

    resources.m4_mailbox.size = 0x50u;
    assert(!hakios_scsc_mif_resources_valid(&resources));
    resources.m4_mailbox.size = 0x180u;
    resources.wlbt_shared_memory.base += 1u;
    assert(!hakios_scsc_mif_resources_valid(&resources));
    resources.wlbt_shared_memory.base -= 1u;
    resources.irq_alive = resources.irq_mbox;
    assert(!hakios_scsc_mif_resources_valid(&resources));
    resources.irq_alive = 53u;
    resources.pmu.size = 0x100u;
    assert(!hakios_scsc_mif_resources_valid(&resources));
    resources.pmu.size = 0x10000u;
    resources.r4_mailbox.base = UINT64_MAX - 0x10u;
    assert(!hakios_scsc_mif_resources_valid(&resources));

    puts("exynos7904_scsc_mif_probe_test: PASS");
    return 0;
}
