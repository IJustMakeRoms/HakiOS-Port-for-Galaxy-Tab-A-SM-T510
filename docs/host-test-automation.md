# Host-side helper test automation

The repository now has a single reproducible host-test entry point:

```sh
make test
```

The Makefile builds and runs the pure C helper tests with C11, common warnings, and warnings-as-errors. GitHub Actions runs the same target on pushes to `main`, pull requests, and manual workflow dispatch.

## Scope and limits

These are host-side unit tests for isolated helper logic. Passing them does **not** establish that the kernel port builds, boots, maps hardware correctly, or has working Wi-Fi, audio, interrupts, or power management. The tests do not touch device hardware. The CI result must be checked in the Actions tab after the workflow runs; adding the workflow is not itself proof that it passed.
