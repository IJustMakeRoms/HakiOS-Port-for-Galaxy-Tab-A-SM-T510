# GICv2 SPI registry helper

Status: pure decision helpers plus a host test source. Not a kernel registry or interrupt driver.

The header provides:
- SPI INTID range validation against the distributor's implemented maximum.
- Attach argument validation, including a non-null-handler flag.
- Finding an existing slot.
- Finding the first free slot that has no handler currently in flight.

The host test covers boundaries, null inputs, duplicate lookup, and the rule that a slot with a non-zero in-flight count cannot be reused.

## Integration requirements

The helpers deliberately do not implement atomics, locks, handler calls, MMIO, interrupt masking, or EOIR. The kernel integration must supply those pieces. In particular:

1. Under the registry lock, reject duplicate INTIDs and reserve a free, idle slot.
2. Publish handler and context before publishing the INTID with release ordering.
3. In interrupt context, acquire-load the INTID, increment the in-flight count with the same sequentially consistent lifetime protocol used by HakiOS, then recheck the INTID before calling the handler.
4. Decrement the in-flight count after the callback.
5. Detach by masking the hardware interrupt, clearing pending state, removing the published INTID with sequentially consistent ordering, and waiting until the in-flight count reaches zero before allowing slot reuse.

These pure helpers do not prove that concurrent attach, dispatch and detach are safe. A real integration still needs concurrency-aware tests and review against the kernel's atomic API. The test source has not yet been compiled or executed in this repository.
