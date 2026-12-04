#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

void saxpy_asm(int n, float A, float X[], float Y[], float Z[]);

// C implementation of the SAXPY operation.
// Calculates Z[i] = A * X[i] + Y[i] for every element in the vectors.
__declspec(noinline) void saxpy_c(int n, float A, float X[], float Y[], float Z[])
{
    int i;

	// Iterate over each element of the vectors and perform the SAXPY operation.
    for (i = 0; i < n; i++) {
        Z[i] = A * X[i] + Y[i];
    }
}

int main(int argc, char *argv[])
{
	// Define the sizes of the vectors to be tested. 
    // The sizes are powers of two, starting from 2^20 (1 MB) to 2^24 (16 MB).
    int sizes[3] = {1 << 20, 1 << 24, 0};

    int n, i, j, k, power; // Variables for the size of the vectors, loop counters, and the power of two for the optional size.
    int correct, allCorrect = 1;
    float A = 2.0f; // Scalar multiplier
	float* X, * Y, * Zc, * Zasm; // Pointers to the input and output vectors for the C and assembly implementations.
    double timeC, timeAsm;
    LARGE_INTEGER start, end, freq;
    char *last;

    // optional third size: use 30 if the computer has enough memory
    if (argc > 1) {
        long p = strtol(argv[1], &last, 10);
        if (last == argv[1] || *last != '\0' || p < 25 || p > 30) {
            printf("Enter a vector exponent from 25 to 30.\n");
            return 1;
        }
        power = (int)p;
        sizes[2] = 1 << power;
    }

    if (!QueryPerformanceFrequency(&freq)) {
        printf("Timer unavailable.\n");
        return 1;
    }

    for (k = 0; k < 3; k++) {
        n = sizes[k];
        if (n == 0) {
            printf("Largest size not tested. Run again with exponent 30 or a supported fallback.\n");
            break;
        }

        X = malloc((size_t)n * sizeof(float));
        Y = malloc((size_t)n * sizeof(float));
        Zc = malloc((size_t)n * sizeof(float));
        Zasm = malloc((size_t)n * sizeof(float));

        if (X == NULL || Y == NULL || Zc == NULL || Zasm == NULL) {
            printf("Not enough memory for n = %d\n", n);
            free(X);
            free(Y);
            free(Zc);
            free(Zasm);
            return 1;
        }

		// Initialize the input vectors X and Y with specific values, and set the output vectors Zc and Zasm to zero.
        for (i = 0; i < n; i++) {
            X[i] = (float)(i % 100 + 1);
            Y[i] = (float)(i % 100 + 11);
            Zc[i] = 0.0f;
            Zasm[i] = 0.0f;
        }

        timeC = 0;
        timeAsm = 0;
        correct = 1;

        // 30 runs, only time the functions
        for (j = 0; j < 30; j++) {
            QueryPerformanceCounter(&start);
            saxpy_c(n, A, X, Y, Zc);
            QueryPerformanceCounter(&end);
            timeC += (double)(end.QuadPart - start.QuadPart) / freq.QuadPart;

            QueryPerformanceCounter(&start);
            saxpy_asm(n, A, X, Y, Zasm);
            QueryPerformanceCounter(&end);
            timeAsm += (double)(end.QuadPart - start.QuadPart) / freq.QuadPart;
        }

        printf("\nn = %d\n", n);
        printf("C version:\n");
        for (i = 0; i < 10; i++) {
            printf("%.1f ", Zc[i]);
        }
        printf("\nx86-64 version:\n");
        for (i = 0; i < 10; i++) {
            printf("%.1f ", Zasm[i]);
        }
        printf("\n");

		// Check the correctness of the results by comparing the outputs of the C and assembly implementations.
        for (i = 0; i < n; i++) {
            if (Zc[i] != (float)(3 * (i % 100) + 13) || Zc[i] != Zasm[i]) {
                correct = 0;
                break;
            }
        }

        if (correct)
            printf("Correctness check: PASSED\n");
        else {
            printf("Correctness check: FAILED at index %d\n", i);
            allCorrect = 0;
        }

		// Print the average execution time for both the C and assembly implementations in milliseconds.
        printf("Average C time: %.6f ms\n", timeC * 1000 / 30);
        printf("Average assembly time: %.6f ms\n", timeAsm * 1000 / 30);

		// Free the allocated memory for the vectors after each test iteration to prevent memory leaks.
        free(X);
        free(Y);
        free(Zc);
        free(Zasm);
    }

	// Return 0 if all tests passed, otherwise return 1 to indicate failure.
    return allCorrect ? 0 : 1;
}
