# Exynos 7904 GICv2 DT `reg` tuple parser

This commit adds a small, host-testable parser for the GICv2 controller's
first two Device Tree `reg` tuples. Under the GICv2 binding these describe
the distributor (GICD) followed by the memory-mapped CPU interface (GICC).
Optional later tuples are accepted but left uninterpreted.

## Contract

- The caller supplies the parent node's actual `#address-cells` and
  `#size-cells` values. The helper never guesses them.
- Cell values must already be converted from Device Tree big-endian encoding
  to host-order `uint32_t` values.
- One- and two-cell addresses and sizes are supported.
- At least two complete tuples are required; partial trailing tuples fail.
- Zero-sized regions and base-plus-size overflow fail.
- Output is assigned only after both required tuples validate.

## Deliberate limits

This is not a Device Tree traversal routine and does not read the live DTB.
It does not map either range, access registers, enable interrupts, or prove
that the resources belong to this tablet. The eventual HakiOS integration
must obtain the property and parent cell counts from its real DT interface,
convert cells correctly, validate the GIC node/compatible, then pass the
decoded ranges through the platform's approved mapping layer.

The test covers 32-bit and 64-bit cell layouts, optional extra tuples,
truncation, invalid cell counts, zero sizes, and overflow. Passing this host
test proves only the parser helper's behavior, not GICv2 hardware support.
