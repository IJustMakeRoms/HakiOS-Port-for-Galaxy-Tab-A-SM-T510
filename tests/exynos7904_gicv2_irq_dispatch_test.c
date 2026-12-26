#include <assert.h>
#include <stdint.h>
#include "../drivers/scsc/exynos7904_gicv2_irq_dispatch.h"

int main(void)
{
    struct exynos7904_gicv2_irq_ack ack;

    ack = exynos7904_gicv2_decode_iar(0x00001c59u);
    assert(ack.iar_token == 0x00001c59u);
    assert(ack.intid == 89u);
    assert(ack.source_cpu == 1u);
    assert(ack.has_acknowledgement);
    assert(exynos7904_gicv2_should_eoi(&ack));

    ack = exynos7904_gicv2_decode_iar(1023u);
    assert(!ack.has_acknowledgement);
    assert(!exynos7904_gicv2_should_eoi(&ack));
    assert(exynos7904_gicv2_classify_irq(1023u) == EXYNOS7904_GICV2_IRQ_SPURIOUS);

    assert(exynos7904_gicv2_classify_irq(0u) == EXYNOS7904_GICV2_IRQ_CPU_SIGNAL);
    assert(exynos7904_gicv2_classify_irq(1u) == EXYNOS7904_GICV2_IRQ_CPU_STOP);
    assert(exynos7904_gicv2_classify_irq(27u) == EXYNOS7904_GICV2_IRQ_VTIMER);
    assert(exynos7904_gicv2_classify_irq(32u) == EXYNOS7904_GICV2_IRQ_SPI);
    assert(exynos7904_gicv2_classify_irq(89u) == EXYNOS7904_GICV2_IRQ_SPI);
    assert(exynos7904_gicv2_classify_irq(1019u) == EXYNOS7904_GICV2_IRQ_SPI);
    assert(exynos7904_gicv2_classify_irq(1024u) == EXYNOS7904_GICV2_IRQ_UNHANDLED);
    assert(!exynos7904_gicv2_should_eoi(0));

    return 0;
}
