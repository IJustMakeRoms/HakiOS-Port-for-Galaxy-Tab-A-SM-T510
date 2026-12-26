# First SCSC MIF protocol port

## What was ported

`drivers/scsc/exynos7904_mif_protocol.h` contains host-testable C helpers for the mailbox interrupt protocol used by the SM-T510's Samsung SCSC platform MIF driver.

The helpers reproduce the relevant behavior from Samsung's `platform_mif.c`:

- Read firmware-to-AP pending channels from `INTMSR0[31:16]`.
- Form write-one-to-clear values for `INTCR0[31:16]`.
- Update firmware-to-AP masks in `INTMR0[31:16]`.
- Form AP-to-firmware doorbell values for `INTGR1[15:0]`.
- Clear AP-to-firmware mask bits in `INTMR1[15:0]`.

All channel indices are checked against the 16-channel limit. Invalid indices and null output pointers are rejected.

## Tests

`tests/exynos7904_mif_protocol_test.c` checks both halves of the mailbox protocol, channel boundaries, preservation of unrelated mask bits, and invalid inputs.

This test covers value calculation only. It does not model MMIO ordering, interrupt delivery, firmware behavior, or the physical mailbox hardware.

## What this is not

This is **not a working Wi-Fi driver** and does not touch hardware. It does not yet:

- map R4/M4 mailbox windows or WLAN shared memory;
- attach MBOX, ALIVE or WDOG interrupts;
- implement GICv2 support;
- perform PMU, reset, clock, or secure-monitor operations;
- load or validate `mx140.bin` or the `lassen_univ` configuration;
- implement SCSC core/HIP4 transport, cfg80211, or HakiOS station/network integration.

Those pieces must be ported in order, with GICv2 and board-resource descriptions established before any interrupt or power writes are enabled.

## Source

Samsung SM-T510 kernel source, `drivers/misc/samsung/scsc/platform_mif.c`, at commit `18ac31143afefd3225e46410179091c01ce29d0f`:
https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/18ac31143afefd3225e46410179091c01ce29d0f/drivers/misc/samsung/scsc/platform_mif.c
