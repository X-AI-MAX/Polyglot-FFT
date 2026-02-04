/**
 * Fast Fourier Transform (FFT) implementation in JavaScript
 * @param {Array<Array<number>>} x - Input complex numbers as [[real, imag], [real, imag], ...]
 * @returns {Array<Array<number>>} - Output complex numbers as [[real, imag], [real, imag], ...]
 * @throws {Error} - If input is not valid
 */
function fft(x) {
    if (!Array.isArray(x)) {
        throw new Error('Input must be an array');
    }
    const n = x.length;
    if (n === 0) {
        return [];
    }
    if (n <= 1) {
        return x.map(c => [Number(c[0]), Number(c[1])]);
    }
    if (!isPowerOfTwo(n)) {
        throw new Error('Input length must be a power of two');
    }
    for (const c of x) {
        if (!Array.isArray(c) || c.length !== 2 || typeof c[0] !== 'number' || typeof c[1] !== 'number') {
            throw new Error('Each element must be a complex number represented as [real, imag]');
        }
    }
    const even = [];
    const odd = [];
    for (let i = 0; i < n; i++) {
        if (i % 2 === 0) {
            even.push(x[i]);
        } else {
            odd.push(x[i]);
        }
    }
    const fftEven = fft(even);
    const fftOdd = fft(odd);
    const result = new Array(n);
    for (let k = 0; k < n / 2; k++) {
        const ang = -2 * Math.PI * k / n;
        const cos = Math.cos(ang);
        const sin = Math.sin(ang);
        const tReal = cos * fftOdd[k][0] - sin * fftOdd[k][1];
        const tImag = cos * fftOdd[k][1] + sin * fftOdd[k][0];
        result[k] = [
            parseFloat((fftEven[k][0] + tReal).toFixed(4)),
            parseFloat((fftEven[k][1] + tImag).toFixed(4))
        ];
        result[k + n / 2] = [
            parseFloat((fftEven[k][0] - tReal).toFixed(4)),
            parseFloat((fftEven[k][1] - tImag).toFixed(4))
        ];
    }
    return result;
}

/**
 * Check if a number is a power of two
 * @param {number} n - Number to check
 * @returns {boolean} - True if n is a power of two, false otherwise
 */
function isPowerOfTwo(n) {
    return (n > 0) && ((n & (n - 1)) === 0);
}

// Module exports for different environments
if (typeof module !== 'undefined' && module.exports) {
    // CommonJS (Node.js)
    module.exports = { fft, isPowerOfTwo };
} else if (typeof define === 'function' && define.amd) {
    // AMD (RequireJS)
    define([], function() {
        return { fft, isPowerOfTwo };
    });
} else {
    // Browser global
    window.fft = fft;
    window.isPowerOfTwo = isPowerOfTwo;
}

// Test case
if (typeof require !== 'undefined' && require.main === module) {
    // Node.js test
    try {
        const input = [
            [1.0, 0.0],
            [2.0, 0.0],
            [3.0, 0.0],
            [4.0, 0.0]
        ];
        console.log('Input:');
        console.log(input.map(c => `${c[0]} + ${c[1]}i`));
        const result = fft(input);
        console.log('\nOutput:');
        console.log(result.map(c => `${c[0]} + ${c[1]}i`));
    } catch (error) {
        console.error('Error:', error.message);
    }
} else if (typeof window !== 'undefined') {
    // Browser test (can be run in browser console)
    console.log('FFT function available as window.fft');
    console.log('Test case: fft([[1,0],[2,0],[3,0],[4,0]])');
}