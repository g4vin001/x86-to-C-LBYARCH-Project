# SAXPY: C and x86-64 Assembly Benchmark

This program compares a C implementation of the SAXPY operation with
x86-64 assembly implementation.

SAXPY computes:

```text
Z[i] = A * X[i] + Y[i]
```

The program runs both implementations on the same input vectors, checks their
results, and reports their average execution times.

## Requirements

- Windows 10 or later (the program uses the Windows API timer functions).
- A 64-bit build environment.
- Microsoft Visual Studio or Visual Studio Build Tools with:
  - **Desktop development with C++** workload
  - MSVC x64 compiler (`cl.exe`)
  - MASM x64 assembler (`ml64.exe`)

The C source includes `windows.h` and uses `QueryPerformanceCounter` and
`QueryPerformanceFrequency`, so this version is Windows-specific.

## Project files

Keep these two source files in the same directory:

| File | Description |
|---|---|
| `main.c` | C implementation, test-data initialization, correctness checks, and timing |
| `saxpy.asm` | MASM x64 implementation of `saxpy_asm` |

## Build

1. Open **x64 Native Tools Command Prompt for VS** (or the equivalent x64
   developer command prompt installed with Visual Studio).
2. Change to the directory containing `main.c` and `saxpy.asm`.
3. Assemble the MASM source:

   ```bat
   ml64 /c saxpy.asm
   ```

   This produces `saxpy.obj`.

4. Compile the C source and link it with the assembly object file:

   ```bat
   cl /nologo /O2 /W4 /TC main.c saxpy.obj /Fe:saxpy.exe
   ```

If the build succeeds, the executable will be named `saxpy.exe`.

## Run

Run the program with no arguments:

```bat
saxpy.exe
```

By default, it tests two vector sizes:

- `2^20` elements (1,048,576)
- `2^24` elements (16,777,216)

You can optionally provide a third vector size by passing an exponent from
**25 through 30**:

```bat
saxpy.exe 25
```

The example adds a test with `2^25` elements (33,554,432). Valid arguments are
integers from `25` to `30`. If the argument is invalid, the program prints an
error message and exits.

## Output

For each tested vector size, the program:

1. Initializes `X` and `Y` with deterministic values and initializes the output
   arrays to zero.
2. Runs the C and assembly implementations 30 times each.
3. Prints the first 10 output values from each implementation.
4. Checks every output element against the expected value and compares the C
   and assembly results.
5. Prints whether the correctness check passed and the average time per run for
   each implementation, in milliseconds.

The expected output at index `i` is:

```text
Z[i] = 3 * (i % 100) + 13
```

A successful test reports:

```text
Correctness check: PASSED
```

The process returns exit code `0` if all tested sizes pass. It returns a
nonzero exit code if a correctness check fails, a required timer is unavailable,
memory allocation fails, or the supplied exponent is invalid.

## Memory considerations

The program allocates four `float` arrays (`X`, `Y`, `Zc`, and `Zasm`) for each
test. Together, these require approximately **16 bytes per vector element**,
excluding small overhead.

| Vector size | Approximate array memory |
|---|---:|
| `2^20` | 16 MiB |
| `2^24` | 256 MiB |
| `2^25` | 512 MiB |
| `2^26` | 1 GiB |
| `2^27` | 2 GiB |
| `2^28` | 4 GiB |
| `2^29` | 8 GiB |
| `2^30` | 16 GiB |

Use a size that fits comfortably in the available memory. A larger exponent may
cause allocation to fail, particularly on systems with limited available RAM.

## Implementation notes

- The C function is `saxpy_c`; the assembly function is `saxpy_asm`.
- The assembly source uses the Microsoft x64 calling convention and MASM syntax.
- The assembly routine processes one `float` element per loop iteration using
  scalar single-precision floating-point instructions.
- Timing is performed with the Windows high-resolution performance counter.
  Only the function calls are timed; initialization, output, and correctness
  checking are outside the timed sections.
- The reported times are averages over 30 runs for each implementation.

## Troubleshooting

- **`ml64` is not recognized:** Open the x64 Native Tools Command Prompt for
  Visual Studio, and confirm that the MASM x64 tools are installed.
- **`cl` is not recognized:** Use the Visual Studio x64 developer command
  prompt and ensure the MSVC C++ build tools are installed.
- **`windows.h` cannot be found:** Build with the Windows SDK installed through
  Visual Studio Installer.
- **Memory allocation fails:** Run without an optional exponent, or choose a
  smaller exponent.
- **Timer unavailable:** The program exits if Windows cannot provide the
  performance-counter frequency.

No license information is specified in the provided source files. Add a
license if you intend to distribute or reuse this program.
