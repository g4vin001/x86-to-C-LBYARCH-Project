# SAXPY: C and x86-64 Assembly Benchmark

This program compares a C implementation of the SAXPY operation with
x86-64 assembly implementation.

SAXPY computes:

```text
Z[i] = A * X[i] + Y[i]
```

The program runs both implementations on the same input vectors, checks their
results, and reports their average execution times.

**Requirements:** Windows, Visual Studio 2022, and the Desktop development with C++ workload.

1. Download or clone this repository.
2. Open Visual Studio and create new project.
3. In Source Files, add existing files: `main.c` and `saxpy.asm`
4. Right-click on Project Folder, go to `Build Customizations...`, check masm, then `OK`.
5. Right-click on `main.c` and go to `Properties`. Under `General`, apply these:
   Exclude From Build -> `No`
   Item Type -> C/C+ Compiler
7. Right-click on `saxpy.asm` and go to `Properties`. Under `General`, apply these:
   Exclude From Build -> `No`
   Item Type -> `Microsoft Macro Assembler`
8. Click `Build` or press `Ctrl + Shift + B` to build the program.
9. Then, press `Ctrl + F5` to run the program.

The program automatically tests vector sizes of `2^20` and `2^24`.

### Testing an Additional Vector Size

To test an additional vector size, open:

**Project → Properties → Configuration Properties → Debugging → Command Arguments**

Enter an exponent from `25` to `30`, then run the program.

For example, entering `25` adds a test with `2^25` elements.

**Note:** Larger vector sizes require more available memory. The program allocates approximately 16 bytes per vector element across its four arrays.

