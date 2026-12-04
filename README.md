# LBYARCH Final Project — C and x86-64 Distance Kernels

## Project Overview

This project implements a kernel in C and x86-64 assembly that computes the Euclidean distance between corresponding two-dimensional coordinate points. The input consists of four single-precision floating-point vectors (`X1`, `X2`, `Y1`, and `Y2`), and the computed distances are stored in the output vector `Z`.

`Z[i] = sqrt((X2[i] - X1[i])² + (Y2[i] - Y1[i])²)`

The C implementation uses `sqrtf()`, while the assembly implementation uses the scalar SIMD registers `xmm0` and `xmm1` and the instructions `movss`, `subss`, `mulss`, `addss`, and `sqrtss`.

## 1. Comparative Execution Time and Performance Analysis

### Test Environment

| Component | Specification |
| --- | --- |
| Processor | [CPU model] |
| RAM | [Installed RAM] |
| Operating system | [Windows version] |
| C compiler and optimization | [MSVC version and actual optimization settings] |
| Assembler | [NASM version] |
| Architecture | x86-64 |

### Benchmark Methodology

Both kernels use the same input vectors, initialized with a fixed random seed of 42. Each kernel is executed 30 times per vector size. Execution time is measured using the Windows high-resolution performance counter (`QueryPerformanceCounter`). Only the kernel calls are timed; memory allocation, input initialization, output printing, and correctness checks are excluded. The average is computed separately for each kernel.

| Vector Size | Number of Elements | C Average Time (s) | x86-64 Average Time (s) | Speedup (C / ASM) |
| --- | ---: | ---: | ---: | ---: |
| 2^20 | 1,048,576 | TBD | TBD | TBD |
| 2^24 | 16,777,216 | TBD | TBD | TBD |
| 2^30 | 1,073,741,824 | TBD | TBD | TBD |

If the largest vector size is reduced because of memory limitations, replace the final row with the size actually tested (2^28 = 268,435,456 or 2^29 = 536,870,912) and explain the reason here. Remove this note after completing the table.

### Short Performance Analysis

The execution times of the C and x86-64 kernels were compared across the three tested vector sizes. At the smallest vector size, [faster kernel] achieved a speedup of [value, using C time / ASM time for ASM speedup]. At the largest vector size, [describe the observed difference or similarity in execution time]. Overall, [summarize which kernel was faster and whether the trend was consistent across sizes].

The assembly kernel explicitly uses scalar SIMD floating-point instructions. However, an optimized C compiler may generate similarly efficient machine instructions. For larger vectors, cache capacity and memory bandwidth may also influence performance, since both implementations read four input vectors and write one output vector. These are possible explanations rather than independently measured causes.

Speedup = Average C execution time / Average x86-64 execution time. A value greater than 1 indicates that the assembly kernel is faster; a value less than 1 indicates that the C kernel is faster.

## 2. C Program Output and Correctness Check

The C kernel is checked against the four expected distances from the given example: 2.5, 1.58113883, 2.692582404, and 1.802775638. The example results should agree within a floating-point tolerance of 0.00001.

[Insert the actual screenshot showing the C output and its explicit correctness-check result.]

![C kernel output and correctness check](screenshots/c-correctness.png)

## 3. x86-64 Program Output and Correctness Check

The x86-64 kernel output is compared element by element against the C kernel output for each benchmark vector size. The program reports a mismatch when the absolute difference exceeds 0.00001. The first ten results from both kernels are displayed, together with their average execution times and the assembly correctness-check result.

[Insert the actual screenshot showing the x86-64 output and correctness-check result. Include all tested vector sizes if possible.]

![x86-64 kernel output and correctness check](screenshots/asm-correctness.png)

## 4. Demonstration Video

[Add the accessible link to the 5–10 minute demonstration video showing the source code, compilation, execution, correctness verification, and comparative results.]
