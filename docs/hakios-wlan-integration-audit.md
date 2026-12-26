# HakiOS WLAN integration audit: Exynos 7904 SCSC

Date: 2026-12-26

## Result

HakiOS already has a useful network-facing abstraction, but its existing phone-radio bring-up is Qualcomm-specific. The SM-T510 uses Samsung's SCSC Maxwell WLAN stack. The next porting task is therefore **a new SCSC link and station backend**, not a rewrite of HakiOS's Ethernet interface or an attempt to reuse the WCN6750 firmware sequence.

This is an architecture/source audit. No SCSC driver has been implemented, compiled, booted, or tested on the SM-T510 by this document.

## HakiOS interfaces verified in upstream source

Audited upstream repository: `oosexgang/hakios-xnu-kernel`, default branch `common`.

### Frame transport: `include/board/net.h`

The kernel's network stack consumes a `struct hakios_net_link`. A hardware link driver:

1. Fills in the link descriptor and calls `hakios_net_attach()` once the radio can carry frames.
2. Sends frames through its `transmit(mbuf_t, length)` callback.
3. Delivers received Ethernet frames through `hakios_net_input()` or `hakios_net_input_unit()`, outside interrupt context.
4. Reports link availability through `hakios_net_link_state()` / `hakios_net_link_state_unit()`.

The contract is Ethernet frames, up to `HAKIOS_NET_FRAME_MAX` (1514 bytes). A Wi-Fi backend must provide Ethernet encapsulation/decapsulation, either in firmware or in the host driver. The network interface layer creates the BSD interface (normally `en0`) independently of the radio implementation.

### Wi-Fi station control: `include/board/sta.h`

The station boundary is `struct hakios_sta_ops`, attached with `hakios_sta_attach()`. It covers radio power, scan, scan results, join, leave, state, channel list, link quality, and the radio MAC address. The Apple80211-facing side requests those operations through the station layer. The station boundary does not carry data frames; those use `include/board/net.h`.

### Driver rules

`Documentation/writing-a-driver.md` requires opt-in boot arguments, board feature checks, addresses from board/SoC data rather than hard-coded constants, a read-only survey level before writes, explicit logging, non-blocking boot, and hardware cleanup on exit. These rules matter for a first Exynos port because WLBT power/reset and shared-memory ownership are not yet validated on HakiOS.

## Why the existing HakiOS Wi-Fi driver cannot be reused

Upstream `drivers/board/wifi.c` is a WCN6750/Qualcomm WPSS implementation. Its firmware lifecycle uses Qualcomm-specific pieces including SMEM, SMP2P, IPCC, AOP/QMP, GLINK/QRTR/QMI, TrustZone SCM calls, and an SMMU context. It then uses ath11k as its radio service implementation.

The SM-T510's Android kernel instead enables Samsung SCSC core/platform/WLAN (`CONFIG_SCSC_CORE`, `CONFIG_SCSC_PLATFORM`, `CONFIG_SCSC_WLAN`) and uses the SCSC Maxwell driver under `drivers/misc/samsung/scsc` and `drivers/net/wireless/scsc`. The device firmware contract found in the device kernel is `mx140.bin` under `/system/etc/wifi`, with the `lassen_univ` platform profile.

Those are different firmware protocols and power/boot architectures. Reusing the WCN6750 sequence, ath11k, Qualcomm GLINK/QMI, or Qualcomm SMMU setup for SCSC would be incorrect.

## SM-T510 hardware facts to feed the backend

From the SM-T510 kernel's Exynos 7885-family base device tree and the GTA3XLWIFI overlay audit:

- SCSC WLBT node compatible: `samsung,scsc_wifibt`.
- R4 mailbox resource: `0x120c0000`, size `0x180`.
- M4 mailbox resource: `0x120e0000`, size `0x180`.
- Interrupt resources: `MBOX`, `ALIVE`, `WDOG`, sourced from the base node.
- PMU syscon phandle: `samsung,syscon-phandle`.
- The board's common and EUR OPEN 03 overlay includes examined so far do not replace this node. Its effective runtime status and final merged DT still need confirmation.
- The SCSC MIF source uses reserved shared memory (or explicit sharedmem base/size properties), maps mailbox resources, requests the named interrupts, resolves the PMU syscon, and participates in WLBT power/reset/start and secure shared-memory access.
- Firmware loader source expects `mx140.bin` and platform configuration files. The matching firmware revision/configuration for this tablet has not been verified or staged.

The mailbox addresses and IRQs above are device-tree source facts, not permission to write those registers. The actual merged tree, interrupt trigger/polarity, reserved-memory region, PMU register semantics, secure-world handoff, and firmware compatibility must be confirmed before any write or startup sequence is attempted.

## Proposed split of work

1. **Exynos SCSC platform/MIF layer:** device-tree resource discovery, MMIO mapping, IRQ registration, shared-memory allocation/ownership, cache/barrier rules, PMU/syscon integration, and safe teardown. This layer must not assume Qualcomm APIs.
2. **SCSC firmware/control layer:** locate and validate the correct `mx140.bin` and matching `lassen_univ` configuration; implement the SCSC firmware boot and control protocol from the Samsung source. Do not copy proprietary firmware into this repository without redistribution permission.
3. **Station adapter:** implement `struct hakios_sta_ops` using the SCSC WLAN control path for power, scan, join, leave, state, channels, and quality.
4. **Frame link adapter:** implement `struct hakios_net_link` using SCSC's data path, with correct 802.11-to-Ethernet conversion and receive/transmit ownership.
5. **Build/test integration:** add an Exynos/SCSC-specific Kconfig selection and host-side tests for parsers, state transitions, mailbox bounds, queue ownership, and failure paths. Keep hardware-touching steps opt-in and survey-only until validated.

## Current status

| Area | Status |
| --- | --- |
| HakiOS network link contract | Source verified |
| HakiOS station-control contract | Source verified |
| Existing HakiOS Wi-Fi backend | Qualcomm WCN6750-specific, not reusable for SCSC |
| SM-T510 SCSC driver family | Confirmed in device kernel config/source |
| WLBT DT mailbox/IRQ/PMU references | Identified in source; merged runtime tree not verified |
| SCSC firmware/configuration match | Not verified |
| Exynos SCSC platform/MIF implementation | Not started |
| HakiOS station and frame adapters | Not started |
| Build, boot, and tablet Wi-Fi test | Not done |

## Source locations

- HakiOS upstream: `https://github.com/oosexgang/hakios-xnu-kernel` (branch `common`)
- HakiOS network contract: `include/board/net.h`
- HakiOS station contract: `include/board/sta.h`
- HakiOS Qualcomm Wi-Fi implementation: `drivers/board/wifi.c`
- HakiOS network interface: `drivers/board/net.c`
- HakiOS driver authoring rules: `Documentation/writing-a-driver.md`
- SM-T510 device kernel: `https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi`
- Samsung SCSC source directories: `drivers/misc/samsung/scsc` and `drivers/net/wireless/scsc`
