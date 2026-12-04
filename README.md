# SAXPY: C and x86-64 Assembly Benchmark

Members:

Garcia, Gavin Rafielo

Guiller, Gerylyn

This project implements and benchmarks the **SAXPY (Single-Precision A·X Plus Y)** operation using C and x86-64 Assembly.

SAXPY performs the following vector operation:

```text
Z[i] = A * X[i] + Y[i]
```

The program executes both implementations using the same input vectors, verifies that their results match, and compares their average execution times.

## Requirements

- Windows (64-bit)
- Visual Studio 2022
- **Desktop development with C++** workload installed
- Microsoft Macro Assembler (MASM), included with the Visual Studio C++ development tools

## Setup and Build Instructions

### 1. Download the Repository

Download or clone this repository to your local machine.

### 2. Create a Visual Studio Project

1. Open Visual Studio 2022.
2. Create a new **Empty Project (C++)**.
3. Select the appropriate project name and location.
4. Create the project.

### 3. Add the Source Files

In **Solution Explorer**:

1. Right-click **Source Files**.
2. Select **Add → Existing Item**.
3. Locate and add the following files:
   - `main.c`
   - `saxpy.asm`

Make sure both files are included in the project.

### 4. Enable MASM Build Customizations

1. Right-click the project in **Solution Explorer**.
2. Select **Build Dependencies → Build Customizations...**.
3. Check the **masm** option.
4. Click **OK**.

This enables Visual Studio to recognize and assemble `.asm` files using Microsoft Macro Assembler.

### 5. Configure the C Source File

1. Right-click `main.c` in Solution Explorer.
2. Select **Properties**.
3. Under **Configuration Properties → General**, configure the following:

| Property | Value |
|---|---|
| Exclude From Build | No |
| Item Type | C/C++ Compiler |

Click **Apply**.

### 6. Configure the Assembly Source File

1. Right-click `saxpy.asm` in Solution Explorer.
2. Select **Properties**.
3. Under **Configuration Properties → General**, configure the following:

| Property | Value |
|---|---|
| Exclude From Build | No |
| Item Type | Microsoft Macro Assembler |

Click **Apply**.

### 7. Configure the Target Platform

Make sure the project is configured to build for **x64**.

1. In the Visual Studio toolbar, locate the Solution Platforms dropdown.
2. Select **x64**.
3. If x64 is unavailable, open **Configuration Manager** and add the x64 platform.

### 8. Build the Project

1. Select **Build → Build Solution**, or press `Ctrl + Shift + B`.
2. Wait for the build process to finish.
3. Check the Output window for any build errors.

### 9. Run the Program

Press `Ctrl + F5` to run the program without debugging.

The program automatically benchmarks the following vector sizes:

- \(2^{20}\) elements
- \(2^{24}\) elements

It also checks the correctness of the results produced by the C and assembly implementations.

## Testing an Additional Vector Size

You can specify additional vector sizes through Visual Studio's command-line arguments.

1. Right-click the project in Solution Explorer.
2. Select **Properties**.
3. Navigate to **Configuration Properties → Debugging**.
4. Locate **Command Arguments**.
5. Enter an exponent between `25` and `30`.
6. Click **Apply**, then run the program using `Ctrl + F5`.

For example, entering:

```text
25
```

adds a benchmark test using \(2^{25}\) elements.

The program uses the specified exponent to determine the additional vector size.

## Memory Requirements

Larger vector sizes require more available memory.

The program allocates four arrays (`A`, `X`, `Y`, and `Z`), each containing single-precision floating-point values (4 bytes per element).

Therefore, the approximate memory requirement is:

\[
\text{Memory} = 4 \times 4 \times N = 16N \text{ bytes}
\]

where \(N\) is the number of vector elements.

| Vector Size | Approximate Memory |
|---|---:|
| \(2^{20}\) | 16 MiB |
| \(2^{24}\) | 256 MiB |
| \(2^{25}\) | 512 MiB |
| \(2^{26}\) | 1 GiB |
| \(2^{27}\) | 2 GiB |
| \(2^{28}\) | 4 GiB |
| \(2^{29}\) | 8 GiB |
| \(2^{30}\) | 16 GiB |

**Note:** These estimates account only for the four vector arrays. Actual memory usage may be higher due to the operating system, program overhead, and other running applications. Very large vector sizes may fail if sufficient contiguous virtual address space or physical memory is unavailable.

## Troubleshooting

If you encounter build errors, check the following:

- **MASM is not recognized:** Make sure the `masm` build customization is enabled.
- **Assembly file is not being compiled:** Verify that `saxpy.asm` has its Item Type set to `Microsoft Macro Assembler`.
- **C file is not being compiled:** Verify that `main.c` has its Item Type set to `C/C++ Compiler`.
- **Cannot open source files:** Make sure both `main.c` and `saxpy.asm` are added to the project and that their file paths are valid.
- **Architecture or linker errors:** Make sure the project is configured for the x64 platform.
- **Program fails with larger vector sizes:** Try a smaller exponent or close other memory-intensive applications.

---

**Note:** The benchmark results may vary depending on your processor, available memory, compiler optimizations, and other running processes.
