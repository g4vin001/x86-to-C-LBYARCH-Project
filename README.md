# SAXPY: C and x86-64 Assembly Benchmark

## Members

- Garcia, Gavin Rafielo
- Guiller, Gerylyn

This project implements and benchmarks the **SAXPY (Single-Precision A·X Plus Y)** operation using C and x86-64 Assembly.

SAXPY performs the following vector operation:

```text
Z[i] = A * X[i] + Y[i]
```

The program executes both implementations using the same input vectors, verifies the correctness of their results, and compares their average execution times.

## Requirements

- Windows (64-bit)
- Visual Studio 2022
- Desktop development with C++ workload
- Microsoft Macro Assembler (MASM)

## Setup and Build Instructions

### 1. Download the Repository

Download or clone this repository to your local machine.

### 2. Create a Visual Studio Project

1. Open Visual Studio 2022.
2. Create a new **Empty Project (C++)**.
3. Specify the project name and location.
4. Create the project.

### 3. Add the Source Files

In Solution Explorer:

1. Right-click **Source Files**.
2. Select **Add → Existing Item**.
3. Locate and add the following files:
   - `main.c`
   - `saxpy.asm`

### 4. Enable MASM Build Customizations

1. Right-click the project in Solution Explorer.
2. Select **Build Dependencies → Build Customizations...**.
3. Check **masm**.
4. Click **OK**.

### 5. Configure the C Source File

1. Right-click `main.c` and select **Properties**.
2. Under **Configuration Properties → General**, configure:

| Property | Value |
|---|---|
| Exclude From Build | No |
| Item Type | C/C++ Compiler |

Click **Apply**.

### 6. Configure the Assembly Source File

1. Right-click `saxpy.asm` and select **Properties**.
2. Under **Configuration Properties → General**, configure:

| Property | Value |
|---|---|
| Exclude From Build | No |
| Item Type | Microsoft Macro Assembler |

Click **Apply**.

### 7. Configure the Target Platform

Make sure the project is configured for **x64**.

### 8. Build and Run

1. Select **Build → Build Solution** or press `Ctrl + Shift + B`.
2. Wait for the build to complete.
3. Press `Ctrl + F5` to run the program without debugging.

The program automatically benchmarks two vector sizes:

- \(2^{20}\) elements
- \(2^{24}\) elements

Each implementation is executed 30 times per vector size. The program calculates the average execution time and checks whether both implementations produce the expected results.

## Testing an Additional Vector Size

To test an additional vector size, specify an exponent through the project's command-line arguments.

1. Right-click the project in Solution Explorer.
2. Select **Properties**.
3. Navigate to **Configuration Properties → Debugging**.
4. Locate **Command Arguments**.
5. Enter an exponent from `25` to `30`.
6. Click **Apply** and run the program using `Ctrl + F5`.

For example:

```text
30
```

This adds a benchmark test using \(2^{30}\) elements.

The program supports exponents from 25 to 30 for this additional test.

## Benchmark Results

The following table presents the actual average execution times obtained from the benchmark tests.

| Vector Size | C Average Time | Assembly Average Time | Correctness |
|---|---:|---:|---|
| \(2^{20}\) (1,048,576) | 3.233660 ms | 1.327340 ms | PASSED |
| \(2^{24}\) (16,777,216) | 50.394333 ms | 19.057297 ms | PASSED |
| \(2^{30}\) (1,073,741,824) | Pending | Pending | Not tested |

**Note:** The \(2^{30}\) benchmark has not been completed due to memory limitations.

## Performance Analysis

The x86-64 assembly implementation consistently outperformed the C implementation in both completed benchmark tests. For \(2^{20}\) elements, the assembly implementation achieved an average execution time of 1.327340 ms, compared to 3.233660 ms for C. For \(2^{24}\) elements, assembly took 19.057297 ms, while C took 50.394333 ms. This means that the assembly implementation was approximately 2.44 to 2.64 times faster across the two tests. This performance difference may be attributed to the assembly implementation's direct control over the instructions used for loading, multiplying, adding, and storing vector elements. However, the results are specific to the tested hardware and compiler configuration, and do not necessarily indicate that assembly will always outperform optimized C implementations.

## Correctness Screenshots
![Correctness-Check](images/correctness-check.png)

### Test 1: Vector Size of \(2^{20}\)
![Benchmark-2^20](images/benchmark-2^20.png)


### Test 2: Vector Size of \(2^{24}\)
![Benchmark-2^24](images/benchmark-2^24.png)


## Memory Requirements

The program allocates four single-precision floating-point arrays (`X`, `Y`, `Zc`, and `Zasm`), each requiring 4 bytes per element.

The approximate memory requirement is:

\[
\text{Memory} = 4 \times 4 \times N = 16N \text{ bytes}
\]

| Vector Size | Approximate Total Memory |
|---|---:|
| \(2^{20}\) | 16 MiB |
| \(2^{24}\) | 256 MiB |
| \(2^{25}\) | 512 MiB |
| \(2^{26}\) | 1 GiB |
| \(2^{27}\) | 2 GiB |
| \(2^{28}\) | 4 GiB |
| \(2^{29}\) | 8 GiB |
| \(2^{30}\) | 16 GiB |

**Note:** These estimates account for the four vector arrays only. Actual memory usage may be higher due to program overhead and other running applications. The \(2^{30}\) test requires approximately 16 GiB just for the arrays, so sufficient available memory is necessary.

## Troubleshooting

- **MASM is not recognized:** Ensure that the `masm` build customization is enabled.
- **Assembly file is not being compiled:** Check that `saxpy.asm` uses the `Microsoft Macro Assembler` item type.
- **C file is not being compiled:** Check that `main.c` uses the `C/C++ Compiler` item type.
- **Cannot open source files:** Verify that both source files are added to the project and their file paths are valid.
- **Architecture or linker errors:** Ensure that the project is configured for x64.
- **Insufficient memory:** Use a smaller vector exponent or close other memory-intensive applications.

---

## Video Presentation
https://youtu.be/0W5PcSYrvw8?si=PG7KNu5WH0jsarCP

