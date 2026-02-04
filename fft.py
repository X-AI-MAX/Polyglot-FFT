import math
from typing import List, Union, Tuple
import numpy as np

def is_power_of_two(n: int) -> bool:
    return (n > 0) and ((n & (n - 1)) == 0)

def fft(x: Union[List[complex], np.ndarray]) -> Union[List[complex], np.ndarray]:
    if isinstance(x, np.ndarray):
        return fft_numpy(x)
    else:
        return fft_list(x)

def fft_list(x: List[complex]) -> List[complex]:
    if not isinstance(x, list):
        raise TypeError("Input must be a list or numpy array")
    n = len(x)
    if n == 0:
        return []
    if not is_power_of_two(n):
        raise ValueError("Input length must be a power of two")
    for val in x:
        if not isinstance(val, complex):
            raise TypeError("All elements must be complex numbers")
    if n <= 1:
        return x.copy()
    even = fft_list(x[0::2])
    odd = fft_list(x[1::2])
    T = [np.exp(-2j * math.pi * k / n) * odd[k] for k in range(n // 2)]
    return [even[k] + T[k] for k in range(n // 2)] + [even[k] - T[k] for k in range(n // 2)]

def fft_numpy(x: np.ndarray) -> np.ndarray:
    if x.ndim != 1:
        raise ValueError("Input must be a 1D numpy array")
    n = len(x)
    if n == 0:
        return x.copy()
    if not is_power_of_two(n):
        raise ValueError("Input length must be a power of two")
    if not np.issubdtype(x.dtype, np.complexfloating):
        raise TypeError("Input must be a complex numpy array")
    if n <= 1:
        return x.copy()
    even = fft_numpy(x[0::2])
    odd = fft_numpy(x[1::2])
    k = np.arange(n // 2)
    T = np.exp(-2j * np.pi * k / n) * odd
    result = np.empty(n, dtype=complex)
    result[:n//2] = even + T
    result[n//2:] = even - T
    return result

if __name__ == "__main__":
    try:
        print("Testing with Python list:")
        x_list = [1+0j, 2+0j, 3+0j, 4+0j]
        print(f"Input: {x_list}")
        result_list = fft(x_list)
        print(f"Output: {[complex(round(c.real, 4), round(c.imag, 4)) for c in result_list]}")
        
        print("\nTesting with numpy array:")
        x_np = np.array([1+0j, 2+0j, 3+0j, 4+0j])
        print(f"Input: {x_np}")
        result_np = fft(x_np)
        print(f"Output: {np.round(result_np, 4)}")
    except Exception as e:
        print(f"Error: {e}")