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
    return 0;
}
