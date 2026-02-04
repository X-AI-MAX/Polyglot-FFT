<?php

namespace FFT;

if (!defined('M_PI')) {
    define('M_PI', 3.14159265358979323846);
}

function is_power_of_two(int $n): bool {
    return ($n > 0) && (($n & ($n - 1)) === 0);
}

/**
 * Fast Fourier Transform (FFT) implementation in PHP
 * @param array $x - Input complex numbers as [[real, imag], [real, imag], ...]
 * @return array - Output complex numbers as [[real, imag], [real, imag], ...]
 * @throws \InvalidArgumentException - If input is not valid
 * @throws \LengthException - If input length is not a power of two
 */
function fft(array $x): array {
    $n = count($x);
    if ($n === 0) {
        return [];
    }
    if (!is_power_of_two($n)) {
        throw new \LengthException('Input length must be a power of two');
    }
    $x = array_values($x);
    foreach ($x as $c) {
        if (!is_array($c) || count($c) !== 2 || !is_numeric($c[0]) || !is_numeric($c[1])) {
            throw new \InvalidArgumentException('Each element must be a complex number represented as [real, imag]');
        }
    }
    if ($n <= 1) {
        return $x;
    }
    $even = [];
    $odd = [];
    for ($i = 0; $i < $n; $i++) {
        if ($i % 2 === 0) {
            $even[] = $x[$i];
        } else {
            $odd[] = $x[$i];
        }
    }
    $fftEven = fft($even);
    $fftOdd = fft($odd);
    $result = [];
    for ($k = 0; $k < $n / 2; $k++) {
        $ang = -2 * M_PI * $k / $n;
        $cos = cos($ang);
        $sin = sin($ang);
        $t_real = $cos * $fftOdd[$k][0] - $sin * $fftOdd[$k][1];
        $t_imag = $cos * $fftOdd[$k][1] + $sin * $fftOdd[$k][0];
        $result[$k] = [
            round($fftEven[$k][0] + $t_real, 4),
            round($fftEven[$k][1] + $t_imag, 4)
        ];
        $result[$k + $n / 2] = [
            round($fftEven[$k][0] - $t_real, 4),
            round($fftEven[$k][1] - $t_imag, 4)
        ];
    }
    return $result;
}

// Test case if run directly
if (basename(__FILE__) === basename($_SERVER['PHP_SELF'])) {
    use FFT\fft;
    try {
        echo "Testing FFT in PHP\n";
        $input = [
            [1.0, 0.0],
            [2.0, 0.0],
            [3.0, 0.0],
            [4.0, 0.0]
        ];
        echo "Input:\n";
        foreach ($input as $c) {
            echo sprintf("%.4f + %.4fi\n", $c[0], $c[1]);
        }
        $result = fft($input);
        echo "\nOutput:\n";
        foreach ($result as $c) {
            echo sprintf("%.4f + %.4fi\n", $c[0], $c[1]);
        }
    } catch (\Exception $e) {
        echo "Error: " . $e->getMessage() . "\n";
        echo $e->getTraceAsString() . "\n";
    }
}

?>