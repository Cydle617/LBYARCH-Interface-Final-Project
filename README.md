# LBYARCH Final Project — C and x86-64 Distance Kernels

## Project Overview

This project implements a kernel in C and x86-64 assembly that computes the Euclidean distance between corresponding two-dimensional coordinate points. The input consists of four single-precision floating-point vectors (`X1`, `X2`, `Y1`, and `Y2`), and the computed distances are stored in the output vector `Z`.

`Z[i] = sqrt((X2[i] - X1[i])² + (Y2[i] - Y1[i])²)`

The C implementation uses `sqrtf()`, while the assembly implementation uses the scalar SIMD registers `xmm0` and `xmm1` and the instructions `movss`, `subss`, `mulss`, `addss`, and `sqrtss`.

## 1. Comparative Execution Time and Performance Analysis

### Benchmark Methodology

Both kernels use the same input vectors, initialized with a fixed random seed of 42. Each kernel is executed 30 times per vector size. Execution time is measured using the Windows high-resolution performance counter (`QueryPerformanceCounter`). Only the kernel calls are timed; memory allocation, input initialization, output printing, and correctness checks are excluded. The average is computed separately for each kernel.

| Vector Size | Number of Elements | C Average Time (s) | x86-64 Average Time (s) | Speedup (C / ASM) |
| --- | ---: | ---: | ---: | ---: |
| 2^20 | 1,048,576 | 0.004891 | 0.002252 | 2.17x |
| 2^24 | 16,777,216 | 0.074156 | 0.022350 | 3.32x |
| 2^30 | 1,073,741,824 | 1.832279 | 1.075521 | 1.70x |

The maximum vector size was reduced from 2^30 to 2^28 to limit memory requirements.

### Short Performance Analysis

Based on the benchmark results, the x86-64 assembly kernel consistently achieved faster average execution times than the C kernel across all three tested vector sizes.

For the vector size of 2^20, the assembly implementation achieved a speedup of 2.17 times, reducing execution time by approximately 53.96%. The greatest performance improvement was observed at 2^24, where the assembly implementation achieved a speedup of 3.32 times and reduced execution time by approximately 69.86%.

For the largest vector size of 2^28, the assembly implementation remained faster, achieving a speedup of 1.70 times and reducing execution time by approximately 41.30%. However, the relative performance advantage decreased compared to the previous vector size. This may be attributed to increasing memory access overhead, cache limitations, and memory bandwidth constraints as the dataset becomes larger.

The performance advantage may also be attributed to the assembly implementation's direct utilization of scalar SIMD floating-point instructions and efficient register usage. Additionally, the benchmarks were conducted using the Debug x64 configuration, which may limit the optimizations applied by the C compiler.

Overall, the results demonstrate that the x86-64 assembly implementation achieved better computational performance than the C implementation under the tested build configuration. However, the relative performance improvement varies depending on the vector size.

Speedup = Average C execution time / Average x86-64 execution time. A value greater than 1 indicates that the assembly kernel is faster; a value less than 1 indicates that the C kernel is faster.

## 2. C Program Output, x86-64 Program Output and Correctness Check

The C kernel is checked against the four expected distances from the given example: 2.5, 1.58113883, 2.692582404, and 1.802775638. The example results should agree within a floating-point tolerance of 0.00001. The x86-64 kernel output is compared element by element against the C kernel output for each benchmark vector size. The program reports a mismatch when the absolute difference exceeds 0.00001. The first ten results from both kernels are displayed, together with their average execution times and the assembly correctness-check result.

<img width="1307" height="580" alt="Output-and-Correctness-Check" src="https://github.com/user-attachments/assets/b73641c8-9ea6-4cda-8269-2bf052ff92a0" />


## 3. Demonstration Video

https://drive.google.com/drive/folders/1q6PReF4gXsDdUY_63qnqfF066HabBlOT?usp=sharing
