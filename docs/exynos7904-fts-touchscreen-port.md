# Exynos 7904 FTS touchscreen port: first portable layer

Target: Samsung Galaxy Tab A SM-T510 (gta3xlwifi, Exynos 7904).

## Verified device wiring

Samsung kernel source commit 18ac31143afefd3225e46410179091c01ce29d0f,
file arch/arm64/boot/dts/exynos/dtbo/exynos7904-gta3xlwifi_common.dtsi,
describes touchscreen@49:
- compatible stm,fts_touch; I2C address 0x49 on i2c_4
- interrupt GPIO gpa0, pin 0
- supplies tsp_dvdd and tsp_avdd
- vendor firmware name tsp_stm/fts1ba90a_gta3.fw

The matching vendor driver is drivers/input/touchscreen/stm_fts1ba90a/
(fts_ts.c, fts_fwu.c, fts_ts.h). Its coordinate record is 8 bytes and
supports 10 contact slots. The record layout follows struct
fts_event_coordinate in the vendor header.

## What this commit ports

drivers/scsc/exynos7904_fts_touch.h is a freestanding, allocation-free
decoder for the vendor 8-byte coordinate record. It uses explicit byte
masks and shifts instead of compiler-dependent C bitfields. It checks
buffer length, contact index (0..9), and PRESS/MOVE/RELEASE action.
The event ID is returned for later controller-specific event classification.
A host test covers decoding and invalid inputs.

## What this does NOT implement

This is not yet a working touchscreen driver. It does not access I2C,
request GPIO/IRQ, sequence regulators, load vendor firmware, classify
non-coordinate FIFO records, track active contacts, or publish multitouch
events to HakiOS. It has not been built in HakiOS or tested on the tablet.
No claim of working taps/swipes is made.

## Remaining integration work

1. Confirm active board DT/DTBO and actual FTS controller revision.
2. Add/verify HakiOS Exynos 7904 I2C controller support for bus 4 and its
   pinmux/clock/reset/power dependencies.
3. Add the FTS GPIO interrupt path with bounded waits and safe teardown.
4. Port controller FIFO/status protocol, firmware policy and reset flow.
5. Bridge contacts into HakiOS board input producer API, preserving ten
   slots and release-all behavior.
6. Add board feature gating, boot argument, level-1 read-only probe,
   host tests, and staged on-device validation.

The vendor firmware blob is not included because it is device firmware and
must not be copied into this repository without appropriate redistribution
rights.
