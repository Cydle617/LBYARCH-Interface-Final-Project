#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>

// x86-64 Assembly Kernel
extern void distance_asm(int n, float* X1, float* X2, float* Y1, float* Y2, float* Z);

// C Kernel
void distance_c(int n, const float* X1, const float* X2, const float* Y1, const float* Y2, float* Z) {
    for (int i = 0; i < n; i++) {
        float dx = X2[i] - X1[i];
        float dy = Y2[i] - Y1[i];
        Z[i] = sqrtf(dx * dx + dy * dy);
    }
}

// Returns high-resolution system timestamp (in seconds) using Windows hardware performance counter
double get_time_sec(void) {
    LARGE_INTEGER freq, counter;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&counter);
    return (double)counter.QuadPart / (double)freq.QuadPart;
}

int main(void) {
    // ------------------------------
    // Can remove this section since it's only used for testing
	// ------------------------------
    // Testing:
    // Sanity check with example values
    int ex_n = 4;
    float ex_X1[] = { 1.5f, 4.0f, 3.5f, 2.0f };
    float ex_X2[] = { 3.0f, 2.5f, 2.5f, 1.0f };
    float ex_Y1[] = { 4.0f, 3.0f, 3.5f, 3.0f };
    float ex_Y2[] = { 2.0f, 2.5f, 1.0f, 1.5f };
    float ex_Zc[4], ex_Zasm[4];

	// Execute using both kernels and compare results
    distance_c(ex_n, ex_X1, ex_X2, ex_Y1, ex_Y2, ex_Zc);
    distance_asm(ex_n, ex_X1, ex_X2, ex_Y1, ex_Y2, ex_Zasm);

	// Print outputs for verification
    printf("--> Example Verification\n");
    printf("C Output:   ");
    for (int i = 0; i < ex_n; i++) printf("%.8f ", ex_Zc[i]);
    printf("\nASM Output: ");
    for (int i = 0; i < ex_n; i++) printf("%.8f ", ex_Zasm[i]);
    printf("\n\n");

    // Benchmarking:
    // Sizes: 2^20, 2^24, 2^30 (Change 30 to 29/28 if running into memory issues)
    // Runs: at least 30 (according to specifications)
    int powers[] = { 20, 24, 30 };
    int runs = 30;

	// Loop through each vector size and benchmark both kernels
    for (int s = 0; s < 3; s++) {
        int p = powers[s];
        int n = 1 << p;
        printf("--> Vector Size n = 2^%d (%d elements)\n", p, n);

		// Allocate memory for vectors
        float* X1 = (float*)malloc((size_t)n * sizeof(float));
        float* X2 = (float*)malloc((size_t)n * sizeof(float));
        float* Y1 = (float*)malloc((size_t)n * sizeof(float));
        float* Y2 = (float*)malloc((size_t)n * sizeof(float));
        float* Z_c = (float*)malloc((size_t)n * sizeof(float));
        float* Z_asm = (float*)malloc((size_t)n * sizeof(float));

		// Check for successful memory allocation
        if (!X1 || !X2 || !Y1 || !Y2 || !Z_c || !Z_asm) {
            printf("Memory allocation failed! Try reducing max power.\n");
            return 1;
        }

        // Initialize coordinate vectors with random values
		srand(42);      // Fixed seed for reproducible data
        for (int i = 0; i < n; i++) {
            X1[i] = ((float)rand() / RAND_MAX) * 100.0f;
            X2[i] = ((float)rand() / RAND_MAX) * 100.0f;
            Y1[i] = ((float)rand() / RAND_MAX) * 100.0f;
            Y2[i] = ((float)rand() / RAND_MAX) * 100.0f;
        }

        // Benchmark for C Kernel in set number of runs
        double total_c = 0.0;
        for (int r = 0; r < runs; r++) {
            double start = get_time_sec();
            distance_c(n, X1, X2, Y1, Y2, Z_c);
            double end = get_time_sec();
            total_c += (end - start);
        }

        // Benchmark for x86-64 ASM Kernel in set number of runs
        double total_asm = 0.0;
        for (int r = 0; r < runs; r++) {
            double start = get_time_sec();
            distance_asm(n, X1, X2, Y1, Y2, Z_asm);
            double end = get_time_sec();
            total_asm += (end - start);
        }

		// Display first 10 elements of Z for both versions to verify correctness
        printf("First 10 (C):   ");
        for (int i = 0; i < 10; i++) printf("%.4f ", Z_c[i]);
        printf("\nFirst 10 (ASM): ");
        for (int i = 0; i < 10; i++) printf("%.4f ", Z_asm[i]);
        printf("\n");

		// Check for mismatches between C and ASM outputs
        int mismatches = 0;
        for (int i = 0; i < n; i++) {
            if (fabsf(Z_c[i] - Z_asm[i]) > 1e-5f) {
                mismatches++;
            }
        }

        if (mismatches == 0) {
            printf("Correctness Check: PASSED (x86-64 kernel output is correct)\n");
        }
        else {
            printf("Correctness Check: FAILED (%d errors)\n", mismatches);
        }

		// Display average execution times for both kernels
        printf("Average Execution Time - C:       %.6f s\n", total_c / runs);
        printf("Average Execution Time - x86-64:  %.6f s\n\n", total_asm / runs);

		// Free allocated memory for vectors
        free(X1); free(X2); free(Y1); free(Y2); free(Z_c); free(Z_asm);
    }

    return 0;
}