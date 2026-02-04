# FFT Multi-Language Implementation

## 项目简介
FFT Multi-Language Implementation是一个快速傅里叶变换（FFT）算法的多语言实现集合，包含Python、C、C++、JavaScript、Java和PHP六种语言版本。每个实现都遵循统一的接口规范，便于开发者在不同平台和语言环境中使用。

## Project Introduction
FFT Multi-Language Implementation is a collection of Fast Fourier Transform (FFT) algorithm implementations in multiple languages, including Python, C, C++, JavaScript, Java, and PHP. Each implementation follows a unified interface specification, making it easy for developers to use in different platforms and language environments.

## FFT算法原理
快速傅里叶变换（FFT）是一种高效计算离散傅里叶变换（DFT）的算法，其时间复杂度为O(n log n)，远优于直接计算DFT的O(n²)复杂度。FFT算法基于分治策略，将一个大的DFT问题分解为多个小的DFT问题进行计算，然后将结果合并。

## FFT Algorithm Principle
The Fast Fourier Transform (FFT) is an efficient algorithm for computing the Discrete Fourier Transform (DFT), with a time complexity of O(n log n), which is much better than the O(n²) complexity of directly computing DFT. The FFT algorithm is based on a divide-and-conquer strategy, decomposing a large DFT problem into multiple small DFT problems for calculation, and then merging the results.

## 编译运行说明

### Python
```bash
python fft.py
```

### C
```bash
gcc -o fft_c fft.c -lm
./fft_c
```

### C++
```bash
g++ -o fft_cpp fft.cpp
./fft_cpp
```

### JavaScript
```bash
node fft.js
```

### Java
```bash
javac FFT.java
java FFT
```

### PHP
```bash
php fft.php
```

## Compilation and Running Instructions

### Python
```bash
python fft.py
```

### C
```bash
gcc -o fft_c fft.c -lm
./fft_c
```

### C++
```bash
g++ -o fft_cpp fft.cpp
./fft_cpp
```

### JavaScript
```bash
node fft.js
```

### Java
```bash
javac FFT.java
java FFT
```

### PHP
```bash
php fft.php
```

## 输入输出说明

### 输入
每个`fft`函数接受一个复数数组作为输入参数，数组长度应为2的幂次方。

### 输出
每个`fft`函数返回一个同样长度的复数数组作为输出结果，包含输入信号的频域表示。

## Input and Output Description

### Input
Each `fft` function accepts a complex array as input parameter, and the array length should be a power of 2.

### Output
Each `fft` function returns a complex array of the same length as the output result, containing the frequency domain representation of the input signal.

## 使用教程

### Python
```python
import fft
import numpy as np

# 创建输入复数数组
input_signal = np.array([1+0j, 2+0j, 3+0j, 4+0j])

# 调用FFT函数
result = fft.fft(input_signal)

# 打印结果
print(result)
```

### JavaScript
```javascript
// 创建输入复数数组
const input = [[1.0, 0.0], [2.0, 0.0], [3.0, 0.0], [4.0, 0.0]];

// 调用FFT函数
const result = fft(input);

// 打印结果
console.log(result);
```

### Java
```java
import FFT;

// 创建输入复数数组
FFT.Complex[] input = {
    new FFT.Complex(1.0, 0.0),
    new FFT.Complex(2.0, 0.0),
    new FFT.Complex(3.0, 0.0),
    new FFT.Complex(4.0, 0.0)
};

// 调用FFT函数
FFT.Complex[] result = FFT.fft(input);

// 打印结果
for (FFT.Complex c : result) {
    System.out.println(c);
}
```

## Usage Tutorial

### Python
```python
import fft
import numpy as np

# Create input complex array
input_signal = np.array([1+0j, 2+0j, 3+0j, 4+0j])

# Call FFT function
result = fft.fft(input_signal)

# Print result
print(result)
```

### JavaScript
```javascript
// Create input complex array
const input = [[1.0, 0.0], [2.0, 0.0], [3.0, 0.0], [4.0, 0.0]];

// Call FFT function
const result = fft(input);

// Print result
console.log(result);
```

### Java
```java
import FFT;

// Create input complex array
FFT.Complex[] input = {
    new FFT.Complex(1.0, 0.0),
    new FFT.Complex(2.0, 0.0),
    new FFT.Complex(3.0, 0.0),
    new FFT.Complex(4.0, 0.0)
};

// Call FFT function
FFT.Complex[] result = FFT.fft(input);

// Print result
for (FFT.Complex c : result) {
    System.out.println(c);
}
```

## 许可证
本项目采用MIT许可证进行开源。

## License
This project is open-sourced under the MIT License.

```
MIT License

Copyright (c) 2026 FFT Multi-Language Implementation

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```