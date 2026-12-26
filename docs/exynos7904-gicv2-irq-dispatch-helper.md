# Exynos 7904 GICv2 interrupt-dispatch helper

Status: pure decoding/classification helper and test source. This is not connected to HakiOS's exception vector or mapped controller hardware.

## Behaviour

- Decodes the 10-bit GICv2 INTID from GICC_IAR.
- Retains the complete 32-bit IAR acknowledgement token for the eventual GICC_EOIR write.
- Extracts the 3-bit source CPU field used by SGI acknowledgements.
- Marks INTIDs 1020–1023 as spurious, for which no EOI is issued.
- Classifies SGI 0 (CPU signal), SGI 1 (CPU stop), PPI 27 (virtual timer), SPIs 32–1019, and unhandled IDs.

## Integration contract

The hardware dispatcher must read GICC_IAR exactly once for each acknowledgement. It must pass the decoded real interrupt to the relevant kernel action or registered SPI callback, then write the original `iar_token` to GICC_EOIR exactly once. It must not EOI a spurious acknowledgement. Preserve the kernel's interrupt-context and interrupt-disable requirements.

A production dispatcher still needs:
- validated GICC/GICD mappings from the final merged device tree;
- per-CPU CPU-interface initialisation and active-token tracking;
- registry concurrency/lifetime handling;
- bounded waits and required memory barriers;
- the real HakiOS exception-handler installation;
- safe unhandled-interrupt masking and diagnostics;
- CPU stop, timer, sleep/wake and loader-return integration.

The test source has not been compiled or run. No hardware access or interrupt enabling is performed here.
