# Exynos 7904 GICv2: device-tree resource discovery plan

Status: source-backed design decision for the port. This is not an implemented
kernel parser or interrupt controller.

## What the upstream code does today

At HakiOS source commit
`af2c28996adea7dabcc63fe323a8170e1e8b9dd3`,
`arch/arm64/kernel/gic_v3_irq.c`:

- looks up the platform-specific path `/arm-io/gic`;
- reads a `reg` property as four 64-bit values;
- interprets those values as distributor base/size and redistributor
  base/size;
- maps the distributor and redistributor; and
- then uses the GICv3 system-register CPU interface.

That discovery path cannot be reused unchanged for the SM-T510's GICv2
controller.

## GICv2 binding contract

The standard ARM GICv1/v2 device-tree binding defines the first two
`reg` regions as:

1. Distributor interface (GICD) base and size.
2. CPU interface (GICC) base and size.

For GICv2 with virtualization extensions, additional regions may describe
GICH and GICV. They are not substitutes for GICC.

The binding also identifies compatible strings such as
`arm,cortex-a15-gic`, which are present in the Exynos-family device-tree
source already audited for this tablet. The final merged SM-T510 tree still
needs to be checked before using any address or size.

## Recommended implementation path

Use a dedicated GICv2 discovery routine rather than changing the meaning of
the GICv3 parser:

1. Locate the actual interrupt-controller node through the runtime device
   tree, using its compatible/property data rather than assuming
   `/arm-io/gic`.
2. Validate that the compatible is supported by the GICv2 backend.
3. Decode the node's address and size cell counts correctly. Do not assume
   that every `reg` property is a native array of 64-bit integers.
4. Require and validate the first two regions (GICD and GICC), including
   non-zero sizes, minimum register coverage and overflow-safe end addresses.
5. Map both regions through HakiOS `ml_io_map()`.
6. Start with a boot-argument-gated read-only probe of GICD identification
   registers. Do not change distributor or CPU-interface state in probe mode.
7. Only after confirming the execution security state and ownership of the
   controller should a separate initialization path configure interrupt
   groups, priorities, masks and CPU interfaces.

The parser should fail closed: absent, malformed, unsupported or ambiguous
resources mean no GICv2 initialization and no interrupt attachment.

## Why the separation matters

The GICv2 CPU interface is memory-mapped (GICC). GICv3's normal CPU interface
is accessed through ICC system registers, with per-CPU redistributor frames.
A GICv2 implementation must not treat a redistributor address as a CPU
interface address or execute GICv3-only ICC register operations.

The HakiOS GICv3 code also assumes affinity routing and GICD_IROUTER for SPIs.
A GICv2 backend needs its own routing and per-CPU setup rules.

## Wi-Fi consequence

The SM-T510's SCSC WLAN path depends on the GICv2 backend before its mailbox
interrupts can be attached. This discovery plan does not enable Wi-Fi and
does not establish the final runtime GIC addresses. Those must come from the
tablet's actual merged device tree and be verified on hardware.
