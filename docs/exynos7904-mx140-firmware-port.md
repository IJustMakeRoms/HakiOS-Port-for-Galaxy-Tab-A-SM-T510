# Exynos 7904 MX140 firmware lookup port

## Scope

This is the first small code unit for the SCSC firmware-loading path. It ports
the **firmware candidate naming policy** used by the SM-T510 reference kernel.
It is not a complete firmware loader and does not make Wi-Fi operational.

## Reference-kernel behavior

The SM-T510 kernel config selects:

- firmware base directory: `/system/etc/wifi`
- platform configuration profile: `lassen_univ`
- default firmware variant: `mx140`

The reference `mx140_file.c` uses the `SCSC_MULTI_RF_CHIP_ID` suffix table:

| Lookup order | Suffix | RF hardware ID |
| --- | --- | --- |
| 1 | empty | `0xff` generic image |
| 2 | `_s612` | `0xb1` |
| 3 | `_s611` | `0xb0` |

The image names are therefore `mx140.bin`, `mx140_s612.bin`, and
`mx140_s611.bin`. The reference loader tries candidates in this order and
continues when a candidate is not found. A non-`ENOENT` error stops lookup.
The actual hardware-revision selection/caching behavior remains to be ported
from the complete SCSC core.

## Code added

- `drivers/scsc/exynos7904_mx140_fw.h`: pure suffix table, bounded path
  builder, and bounded copy of an already-read image into caller-provided memory.
- `tests/exynos7904_mx140_fw_test.c`: host tests for candidate order, path
  construction, invalid segments, invalid indices and short output buffers.

The helper performs no filesystem access, image parsing, signature checking,
memory allocation, cache maintenance, MMIO, SMC, or WLBT startup. Its staging
routine only copies bytes supplied by a future file-reader into caller-provided
memory after checking the size. It does not establish that the destination is
reserved or visible to WLBT. It deliberately refuses path separators in the variant/suffix.

## What remains before firmware can load

1. A HakiOS-supported, bounded file-read interface and lifetime/ownership rules.
   The new staging helper can accept the bytes once that reader exists.
2. Exact firmware and configuration files from a legally usable, matching
   SM-T510 stock firmware set. The binary blobs are not included here.
3. A reviewed firmware image format/size check based on the matching SCSC
   implementation, not an invented header.
4. A board-validated WLBT shared-memory reservation and cache-coherency path.
5. The Exynos secure-world/TZASC and PMU prerequisites, with their interfaces
   verified before any call or register write.
6. Working GICv2 interrupt handling for MBOX, ALIVE and WDOG.
7. The SCSC boot handshake, error recovery, and WLAN service/network adapter.

The inspected HakiOS driver API documents MMIO, memory mapping, cache helpers,
threads and a RAM-disk interface, but this repository has not yet established
a supported general file-loading API for the SCSC firmware files. Do not
pretend the path builder can read `mx140.bin`.

## Status

- Candidate lookup policy: implemented as a pure helper.
- Host tests: added; execution/CI result not yet verified.
- Firmware binary: not included.
- Firmware loaded by HakiOS: no.
- WLBT started: no.
- Wi-Fi working: no.
