#ifndef HAKIOS_EXYNOS7904_I2C_CLOCK_H
#define HAKIOS_EXYNOS7904_I2C_CLOCK_H

#include <stdint.h>

/* Pure S3C2440-compatible clock calculations, matching Samsung's driver. */
#define EXYNOS7904_I2C_CLOCK_PRESCALE_16  16u
#define EXYNOS7904_I2C_CLOCK_PRESCALE_512 512u
#define EXYNOS7904_I2C_CLOCK_SCALE_MAX   17u

struct exynos7904_i2c_clock_plan {
    uint32_t prescaler;
    uint32_t scale;
    uint32_t actual_khz;
    uint32_t con_bits;
    uint32_t sda_delay_bits;
};

/*
 * clkin_khz and target_khz are expressed in kHz, as in the Samsung
 * s3c24xx_i2c_clockrate() path. Returns 1 on success, 0 on invalid input.
 */
static inline int
exynos7904_i2c_clock_plan(uint32_t clkin_khz, uint32_t target_khz,
                          uint32_t sda_delay_ns,
                          struct exynos7904_i2c_clock_plan *out)
{
    uint32_t divs;
    uint32_t prescaler;
    uint64_t product;
    uint64_t delay;

    if (!out || !clkin_khz || !target_khz)
        return 0;

    divs = clkin_khz / target_khz;
    prescaler = (divs > (16u * 16u))
                    ? EXYNOS7904_I2C_CLOCK_PRESCALE_512
                    : EXYNOS7904_I2C_CLOCK_PRESCALE_16;

    divs = (divs + prescaler - 1u) / prescaler;
    if (divs == 0u)
        divs = 1u;
    if (divs > EXYNOS7904_I2C_CLOCK_SCALE_MAX)
        divs = EXYNOS7904_I2C_CLOCK_SCALE_MAX;

    product = (uint64_t)divs * prescaler;
    out->prescaler = prescaler;
    out->scale = divs;
    out->actual_khz = (uint32_t)(clkin_khz / product);
    out->con_bits = (divs - 1u) & 0x0fu;
    if (prescaler == EXYNOS7904_I2C_CLOCK_PRESCALE_512)
        out->con_bits |= (1u << 6);

    /* Samsung's IICLC delay formula; board value is 100 ns. */
    delay = ((uint64_t)clkin_khz * sda_delay_ns + 999999u) / 1000000u;
    delay = (delay + 4u) / 5u;
    if (delay > 3u)
        delay = 3u;
    out->sda_delay_bits = (uint32_t)delay;
    if (sda_delay_ns)
        out->sda_delay_bits |= (1u << 2);

    return out->actual_khz <= target_khz;
}

#endif
