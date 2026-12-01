#include <stdio.h>
void saxpy_asm(int n, float A, float X[], float Y[], float Z[]);

void saxpy_c(int n, float A, float X[], float Y[], float Z[])
{
    int i;
    for (i = 0; i < n; i++) {
        Z[i] = A * X[i] + Y[i];
    }
}

int main(void)
{
    int n = 10;
    float A = 2.0f;
    float X[10], Y[10], Zc[10], Zasm[10];
    int i;
    int correct = 1;

    for (i = 0; i < n; i++) {
        X[i] = (float)(i + 1);
        Y[i] = (float)(i + 11);
        Zc[i] = 0.0f;
        Zasm[i] = 0.0f;
    }

    saxpy_c(n, A, X, Y, Zc);
    saxpy_asm(n, A, X, Y, Zasm);

    printf("C version:\n");
    for (i = 0; i < n; i++) {
        printf("%.1f ", Zc[i]);
    }
    printf("\n\nx86-64 version:\n");
    for (i = 0; i < n; i++) {
        printf("%.1f ", Zasm[i]);
    }
    printf("\n\n");

    for (i = 0; i < n; i++) {
        if (Zc[i] != Zasm[i]) {
            correct = 0;
            break;
        }
    }

    if (correct)
        printf("Correctness check: PASSED\n");
    else
        printf("Correctness check: FAILED\n");

    return correct ? 0 : 1;
}
