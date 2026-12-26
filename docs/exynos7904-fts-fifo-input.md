# FTS FIFO event-to-input path

The Samsung FTS driver defines register 0x60 as FTS_READ_ONE_EVENT and
uses 8-byte records. The event ID is bits 1:0 of byte 0; coordinate events
have ID 0. Other IDs (status, gesture and vendor) are deliberately ignored
by this first input path rather than misreported as finger coordinates.

This helper reads one FIFO record through a caller-supplied I2C transport
callback, decodes coordinate records, converts native 1199 x 1919 panel
coordinates to HakiOS's 0..65535 range, and calls a post callback. The
post callback must ultimately call hakios_touch_post() in thread context.
The GPIO interrupt handler should only wake a worker; it must not perform
I2C or call hakios_touch_post directly.

The helper is not a hardware driver: no Exynos I2C4 backend, GPIO interrupt,
power control, reset, FIFO drain scheduling, firmware update or controller
startup is provided. The caller must drain up to the controller's 32-event
FIFO limit according to the device's left_event field, handle transport
errors and issue release-all on reset/suspend. Do not flash controller
firmware as part of initial bring-up.
