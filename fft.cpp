#include <iostream>
#include <vector>
#include <complex>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

bool is_power_of_two(size_t n) {
    return (n > 0) && ((n & (n - 1)) == 0);
}

std::vector<std::complex<double>> fft(std::vector<std::complex<double>> x) {
    size_t n = x.size();
    if (n == 0) {
        return x;
    }
    if (n <= 1) {
        return x;
    }
    if (!is_power_of_two(n)) {
        throw std::invalid_argument("Input size must be a power of two");
    }
    std::vector<std::complex<double>> even(n / 2);
    std::vector<std::complex<double>> odd(n / 2);
    for (size_t i = 0; i < n / 2; ++i) {
        even[i] = x[2 * i];
        odd[i] = x[2 * i + 1];
    }
    even = fft(even);
    odd = fft(odd);
    std::vector<std::complex<double>> result(n);
    for (size_t k = 0; k < n / 2; ++k) {
        // 修复：改为负指数
        std::complex<double> t = std::polar(1.0, -2 * M_PI * k / n) * odd[k];  // ← 修复此行符号
        result[k] = even[k] + t;
        result[k + n / 2] = even[k] - t;
    }
    return result;
}

int main() {
    std::vector<std::complex<double>> x = {
        {1.0, 0.0},
        {2.0, 0.0},
        {3.0, 0.0},
        {4.0, 0.0}
    };
    std::cout << "Input:" << std::endl;
    for (const auto& c : x) {
        std::cout << c.real() << " + " << c.imag() << "i" << std::endl;
    }
    try {
        std::vector<std::complex<double>> result = fft(x);
        std::cout << "\nOutput:" << std::endl;
        for (const auto& c : result) {
            std::cout << c.real() << " + " << c.imag() << "i" << std::endl;
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}