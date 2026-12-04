# SAXPY: C and x86-64 Assembly Benchmark

This program compares a C implementation of the SAXPY operation with
x86-64 assembly implementation.

SAXPY computes:

```text
Z[i] = A * X[i] + Y[i]
```

The program runs both implementations on the same input vectors, checks their
results, and reports their average execution times.


## Quick Start

**Requirements:** Windows, Visual Studio 2022, and the Desktop development with C++ workload.

1. Download or clone this repository.
2. Open `LBYARCH_x86-C.slnx` using Visual Studio.
3. Select **Release** and **x64** from the configuration toolbar.
4. Select **Build → Build Solution** or press `Ctrl + Shift + B`.
5. Press `Ctrl + F5` to run the program.

The program automatically tests vector sizes of `2^20` and `2^24`.

### Testing an Additional Vector Size

To test an additional vector size, open:

**Project → Properties → Configuration Properties → Debugging → Command Arguments**

Enter an exponent from `25` to `30`, then run the program.

For example, entering `25` adds a test with `2^25` elements.

**Note:** Larger vector sizes require more available memory. The program allocates approximately 16 bytes per vector element across its four arrays.

