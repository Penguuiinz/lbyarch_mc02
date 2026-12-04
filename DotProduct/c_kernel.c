// C kernel
void cdot(long long n, double* A, double* B, double* sdot) {
    double sum = 0.0;
    for (long long i = 0; i < n; i++) {
        sum += A[i] * B[i];
    }
    *sdot = sum;
}
