#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <windows.h>

#define RUNS 30

// Kernel functions
extern void cdot(long long n, double* A, double* B, double* sdot);    // c_kernel.c
extern void asmdot(long long n, double* A, double* B, double* sdot);  // asmfunc.asm

// Timer in seconds
double now_seconds(void) {
    LARGE_INTEGER freq, t;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&t);
    return (double)t.QuadPart / (double)freq.QuadPart;
}

// Free RAM in bytes
unsigned long long free_ram(void) {
    MEMORYSTATUSEX ms;
    ms.dwLength = sizeof(ms);
    GlobalMemoryStatusEx(&ms);
    return ms.ullAvailPhys;
}

int main(void) {
    int exponents[] = { 20, 24, 30 };
    int num_sizes = sizeof(exponents) / sizeof(exponents[0]);

    srand((unsigned int)time(NULL));

#ifdef _DEBUG
    printf("Build configuration: DEBUG\n");
#else
    printf("Build configuration: RELEASE\n");
#endif
    printf("Runs per kernel: %d\n\n", RUNS);

    for (int s = 0; s < num_sizes; s++) {
        int e = exponents[s];

        // If 2^30 does not fit in RAM, use 2^29 or 2^28
        while (e > 28 && 2ULL * (1ULL << e) * sizeof(double) > free_ram() / 100 * 85) {
            printf("Not enough RAM for n = 2^%d, using 2^%d instead\n", e, e - 1);
            e--;
        }

        long long n = 1LL << e;
        double* A = (double*)malloc(n * sizeof(double));
        double* B = (double*)malloc(n * sizeof(double));

        if (A == NULL || B == NULL) {
            printf("Memory allocation failed for n = 2^%d. Skipping.\n\n", e);
            free(A);
            free(B);
            continue;
        }

        // Initialize vectors with random values
        for (long long i = 0; i < n; i++) {
            A[i] = (double)rand() / RAND_MAX;
            B[i] = (double)rand() / RAND_MAX;
        }

        double sdot_c = 0.0, sdot_asm = 0.0;
        double total_c = 0.0, total_asm = 0.0;
        int mismatches = 0;

        for (int r = 0; r < RUNS; r++) {
            double start, end;

            // C kernel
            start = now_seconds();
            cdot(n, A, B, &sdot_c);
            end = now_seconds();
            total_c += end - start;

            // x86-64 kernel
            start = now_seconds();
            asmdot(n, A, B, &sdot_asm);
            end = now_seconds();
            total_asm += end - start;

            // Check x86-64 result against C result
            if (fabs(sdot_c - sdot_asm) > 1e-12 * fabs(sdot_c))
                mismatches++;
        }

        printf("=============== n = 2^%d (%lld elements) ===============\n", e, n);
        printf("C kernel      : sdot = %.6f   | avg time = %10.4f ms\n", sdot_c, total_c / RUNS * 1000.0);
        printf("x86-64 kernel : sdot = %.6f   | avg time = %10.4f ms\n", sdot_asm, total_asm / RUNS * 1000.0);
        printf("Difference (C - x86-64) = %.3e\n", sdot_c - sdot_asm);

        if (mismatches == 0)
            printf("Correctness check: x86-64 kernel output is CORRECT (matches C in all %d runs)\n\n", RUNS);
        else
            printf("Correctness check: x86-64 kernel output is INCORRECT (%d of %d runs differ)\n\n", mismatches, RUNS);

        free(A);
        free(B);
    }

    printf("Press Enter to exit...");
    getchar();
    return 0;
}
