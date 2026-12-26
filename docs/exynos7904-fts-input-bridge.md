# FTS input bridge layer

The SM-T510 vendor DTS supplies native panel maxima 1199 x 1919.
HakiOS include/board/input.h defines hakios_touch_post(type, finger, x, y)
and its coordinate space as 0..65535 on each axis. It also explicitly says
the producer must call hakios_touch_post outside interrupt context.

This layer converts the decoded FTS PRESS/MOVE/RELEASE actions into HakiOS
DOWN/MOVE/UP sample types and scales native coordinates to HakiOS's range.
The caller must drain/process FTS FIFO records in a worker thread, then call
hakios_touch_post with the converted sample. Do not call it directly from
the GPIO interrupt handler.

Still missing: actual I2C4 controller support or verified bus pin mapping,
FTS reset/power sequencing, IRQ delivery, FIFO draining/event classification,
controller initialization/firmware policy, active-contact tracking and
release-all recovery. The HakiOS tree currently exposes a GPIO bit-banged I2C
helper for selected board pins, not a verified Exynos 7904 I2C4 bus instance.
Do not guess SDA/SCL pins or bit-bang an unknown bus. This bridge is not a
complete or hardware-tested touchscreen driver.
