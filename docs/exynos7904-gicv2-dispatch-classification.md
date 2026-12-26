# GICv2 interrupt classification helper

The upstream HakiOS GICv3 dispatcher uses these IDs:
- SGI 0: kernel CPU signal.
- SGI 1: stop a CPU for return to the loader.
- PPI 27: EL1 virtual timer.
- SPI 32–1019: attachable shared peripheral interrupts.
- INTIDs 1020–1023: spurious/no-interrupt acknowledgements.

The new `drivers/scsc/exynos7904_gicv2_dispatch.h` expresses only this
classification as a pure function. The companion host test covers the two
kernel SGIs, timer PPI, SPI boundaries, unsupported private interrupts,
spurious range, and the first out-of-range ID.

## What it does not do

It does not read GICC_IAR, call handlers, mask an unhandled interrupt, write
GICC_EOIR, configure priorities, attach SPIs, or send SGIs. In particular,
classification of an SPI is not proof that its device interrupt is correctly
routed or safe to enable.

The helper mirrors the IDs found in the inspected HakiOS GICv3 source at
`af2c28996adea7dabcc63fe323a8170e1e8b9dd3`. The SM-T510's final merged
device tree and timer configuration still need validation before the IDs can
be used by a live GICv2 backend.

No hardware is accessed and Wi-Fi is not enabled by this change.
