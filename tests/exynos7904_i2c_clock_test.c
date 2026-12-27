#include <assert.h>
#include <stdint.h>
#include "exynos7904_i2c_clock.h"

int main(void)
{
    struct exynos7904_i2c_clock_plan p;

    /* Typical 400 kHz request from a 66 MHz rate clock. */
    assert(exynos7904_i2c_clock_plan(66000u, 400u, 100u, &p));
    assert(p.prescaler == 16u);
    assert(p.scale == 11u);
    assert(p.actual_khz == 375u);
    assert(p.con_bits == 10u);
    assert(p.sda_delay_bits == 5u);

    /* Low target selects the 512 prescaler. */
    assert(exynos7904_i2c_clock_plan(66000u, 100u, 100u, &p));
    assert(p.prescaler == 512u);
    assert(p.scale == 2u);
    assert(p.actual_khz == 64u);
    assert((p.con_bits & (1u << 6)) != 0u);

    /* Scale is clamped exactly as in the Samsung implementation. */
    assert(exynos7904_i2c_clock_plan(66000u, 1u, 0u, &p));
    assert(p.scale == 17u);
    assert(p.sda_delay_bits == 0u);

    assert(!exynos7904_i2c_clock_plan(0u, 400u, 100u, &p));
    assert(!exynos7904_i2c_clock_plan(66000u, 0u, 100u, &p));
    assert(!exynos7904_i2c_clock_plan(66000u, 400u, 100u, 0));

    return 0;
}
