#include <assert.h>
#include <stdint.h>
#include "drivers/scsc/exynos7904_fts_irq_route.h"

int main(void)
{
    uint32_t intid = 0;
    assert(exynos7904_gpa0_pin_valid(0));
    assert(exynos7904_gpa0_pin_valid(7));
    assert(!exynos7904_gpa0_pin_valid(8));
    for (uint32_t pin = 0; pin < 8; ++pin) {
        assert(exynos7904_gpa0_gic_intid(pin, &intid));
        assert(intid == 32u + pin);
    }
    assert(exynos7904_fts_gic_intid(&intid));
    assert(intid == 32u);
    assert(!exynos7904_gpa0_gic_intid(8u, &intid));
    assert(!exynos7904_gpa0_gic_intid(0u, 0));
    struct hakios_gicv2_spi_plan plan;
    assert(exynos7904_fts_gic_spi_plan(1019u, 1u, 0x80u, false, &plan));
    assert(plan.disable_offset == 0x180u);
    assert(plan.disable_mask == 1u);
    assert(plan.enable_offset == 0x100u);
    assert(plan.enable_mask == 1u);
    assert(!exynos7904_fts_gic_spi_plan(31u, 1u, 0x80u, false, &plan));
    assert(!exynos7904_fts_gic_spi_plan(1019u, 0u, 0x80u, false, &plan));
    return 0;
}
