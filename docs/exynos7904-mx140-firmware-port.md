# Exynos 7904 MX140 firmware loader policy port

## Implemented

- `drivers/scsc/exynos7904_mx140_fw.h` now contains Samsung's RF-ID suffix
  table, bounded path construction, callback-driven firmware request policy,
  and bounded staging into caller-provided memory.
- `tests/exynos7904_mx140_fw_test.c` covers candidate order, missing-file
  fallback, stopping on other I/O errors, path validation, and bounded copy.

The inspected SM-T510 reference loader tries `mx140.bin` first, then
`mx140_s612.bin` (RF ID `0xb1`), then `mx140_s611.bin` (RF ID `0xb0`).
Only a missing-file result advances to the next candidate. The reference
defconfig selects the `lassen_univ` configuration profile.

## Still missing

This is a portable loader-policy component, not a complete hardware loader.
A real HakiOS filesystem adapter is not implemented. Firmware and HCF blobs
are not included. Image format and authenticity are not checked. The copy
destination is not proven to be WLBT-visible reserved memory. No cache
maintenance, secure-world/TZASC setup, PMU sequence, mailbox handshake, or
WLBT boot is performed. No working Wi-Fi is claimed.

Do not substitute firmware from a merely similar Samsung model. The exact
SM-T510 image and configuration set must be verified before device testing.

## Next integration work

1. Implement callbacks against a supported HakiOS file API and define buffer ownership.
2. Port Samsung's image size and validation rules from the same reference revision.
3. Obtain the RF hardware ID from the device rather than assuming a suffix.
4. Validate WLBT memory, cache coherency, secure-world setup, PMU, GICv2 and mailbox startup.
5. Keep bring-up read-only until board resources and interfaces are proven.

## Status

- Request policy: implemented as a portable callback helper.
- Host tests: added; CI execution not yet verified.
- Firmware binary/configuration: not included.
- HakiOS filesystem adapter: not implemented.
- WLBT firmware boot: not implemented.
- Working Wi-Fi: no.