#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

typedef struct {
    double real;
    double imag;
} Complex;

int is_power_of_two(int n) {
    return (n > 0) && ((n & (n - 1)) == 0);
}

int fft(Complex *x, int n) {
    if (n <= 1) {
        return 0;
    }
    if (!is_power_of_two(n)) {
        return -1;
    }
    Complex *even = malloc(n / 2 * sizeof(Complex));
    Complex *odd = malloc(n / 2 * sizeof(Complex));
    if (even == NULL || odd == NULL) {
        free(even);
        free(odd);
        return -2;
    }
    for (int i = 0; i < n / 2; i++) {
        even[i] = x[2 * i];
        odd[i] = x[2 * i + 1];
    }
    if (fft(even, n / 2) != 0 || fft(odd, n / 2) != 0) {
        free(even);
        free(odd);
        return -3;
    }
    for (int k = 0; k < n / 2; k++) {
        // 修复：改为负指数
        double ang = -2 * M_PI * k / n;  // ← 修复此行符号
        Complex t;
        t.real = cos(ang) * odd[k].real - sin(ang) * odd[k].imag;
        t.imag = cos(ang) * odd[k].imag + sin(ang) * odd[k].real;
        x[k].real = even[k].real + t.real;
        x[k].imag = even[k].imag + t.imag;
        x[k + n / 2].real = even[k].real - t.real;
        x[k + n / 2].imag = even[k].imag - t.imag;
    }
    free(even);
    free(odd);
    return 0;
}

void print_complex(Complex *x, int n) {
    for (int i = 0; i < n; i++) {
        printf("%.4f + %.4fi\n", x[i].real, x[i].imag);
    }
}

int main() {
    int n = 4;
    Complex x[] = {
        {1.0, 0.0},
        {2.0, 0.0},
        {3.0, 0.0},
        {4.0, 0.0}
    };
    printf("Input:\n");
    print_complex(x, n);
    int result = fft(x, n);
    if (result != 0) {
        printf("FFT failed with error code: %d\n", result);
        return 1;
    }
    printf("\nOutput:\n");
    print_complex(x, n);
    return 0;
}