# NumberNexus / 数论枢纽

A Modern C++ Number Theory Library for Mathematical Competitions and Educational Purposes  
面向数学竞赛和教育的现代C++数论库

## Overview / 概述

NumberNexus is a comprehensive C++ library designed to provide efficient implementations of fundamental number theory algorithms. Created by Frontier for mathematical competition preparation and educational use, this library covers essential topics including:

NumberNexus 是一个全面的C++库，旨在提供基础数论算法的高效实现。由Frontier为数学竞赛准备和教育用途创建，该库涵盖以下核心主题：

- **Basic Arithmetic**: GCD, LCM, Extended Euclidean Algorithm  
  **基础算术**: 最大公约数、最小公倍数、扩展欧几里得算法
- **Modular Arithmetic**: Modular exponentiation, inverses, linear congruences  
  **模运算**: 模幂运算、模逆元、线性同余方程
- **Prime Numbers**: Primality testing, sieve algorithms, prime factorization  
  **素数**: 素性测试、筛法、质因数分解
- **Diophantine Equations**: Linear equations and solution finding  
  **丢番图方程**: 线性方程及求解
- **Chinese Remainder Theorem**: Solving systems of congruences  
  **中国剩余定理**: 解同余方程组
- **Number Theory Functions**: Euler's totient, Möbius function, divisor functions  
  **数论函数**: 欧拉函数、莫比乌斯函数、除数函数
- **Combinatorial Number Theory**: Binomial coefficients modulo prime  
  **组合数论**: 模素数的二项式系数

## Features / 特性

- **Header-only library**: Easy to integrate into any C++ project  
  **仅头文件库**: 易于集成到任何C++项目中
- **Template-based**: Works with any integer type (int, long, int64_t, etc.)  
  **基于模板**: 适用于任何整数类型（int、long、int64_t等）
- **Educational focus**: Clear documentation and examples  
  **教育导向**: 清晰的文档和示例
- **Competition-ready**: Optimized algorithms for mathematical competitions  
  **竞赛就绪**: 为数学竞赛优化的算法
- **Comprehensive testing**: Extensive test suite to ensure correctness  
  **全面测试**: 广泛的测试套件确保正确性
- **MIT Licensed**: Free to use, modify, and distribute  
  **MIT许可证**: 免费使用、修改和分发

## Installation / 安装

### Method 1: Header-only (Recommended) / 方法1：仅头文件（推荐）
Simply copy the `include/NumberNexus` directory to your project and include the main header:  
只需将 `include/NumberNexus` 目录复制到您的项目中并包含主头文件：

```cpp
#include "NumberNexus/NumberNexus.hpp"
```

### Method 2: Git Submodule / 方法2：Git子模块
```bash
git submodule add https://github.com/yourusername/NumberNexus.git
```

## Quick Start / 快速开始

```cpp
#include <iostream>
#include "NumberNexus/NumberNexus.hpp"

using namespace NumberNexus;

int main() {
    // Basic GCD and LCM / 基础最大公约数和最小公倍数
    std::cout << "gcd(12, 18) = " << gcd(12, 18) << "\n";
    std::cout << "lcm(12, 18) = " << lcm(12, 18) << "\n";
    
    // Modular arithmetic / 模运算
    std::cout << "2^10 mod 1000 = " << mod_pow(2, 10, 1000) << "\n";
    
    // Prime checking / 素数检查
    std::cout << "Is 17 prime? " << (is_prime(17) ? "Yes" : "No") << "\n";
    
    return 0;
}
```

## API Reference / API参考

### Basic Arithmetic / 基础算术

```cpp
template<typename T> T gcd(T a, T b);
template<typename T> T lcm(T a, T b);
template<typename T> T extended_gcd(T a, T b, T& x, T& y);
```

### Modular Arithmetic / 模运算

```cpp
template<typename T> T mod_pow(T base, T exponent, T modulus);
template<typename T> T mod_inverse(T a, T modulus);
template<typename T> std::vector<T> solve_linear_congruence(T a, T b, T m);
```

### Prime Numbers / 素数

```cpp
template<typename T> bool is_prime(T n);
template<typename T> std::vector<T> sieve_of_eratosthenes(T n);
template<typename T> std::vector<std::pair<T, T>> prime_factorization(T n);
```

### Diophantine Equations / 丢番图方程

```cpp
template<typename T> bool solve_diophantine(T a, T b, T c, T& x, T& y);
template<typename T> std::vector<std::pair<T, T>> find_all_diophantine_solutions(
    T a, T b, T c, T x_min, T x_max, T y_min, T y_max);
```

### Chinese Remainder Theorem / 中国剩余定理

```cpp
template<typename T> T chinese_remainder_theorem(
    const std::vector<T>& remainders, const std::vector<T>& moduli);
```

### Number Theory Functions / 数论函数

```cpp
template<typename T> T euler_totient(T n);
template<typename T> T divisor_function(T n, T k);
template<typename T> T mobius_function(T n);
```

### Utility Functions / 实用函数

```cpp
template<typename T> bool are_coprime(T a, T b);
template<typename T> T factorial_mod(T n, T m);
template<typename T> T binomial_mod(T n, T k, T m);
```

## Examples / 示例

Check the `examples/` directory for complete usage examples:  
查看 `examples/` 目录获取完整使用示例：

```bash
# Compile and run basic example / 编译并运行基础示例
g++ -std=c++11 -I./include examples/basic_example.cpp -o basic_example
./basic_example
```

## Running Tests / 运行测试

```bash
# Compile and run tests / 编译并运行测试
g++ -std=c++11 -I./include tests/test_basic.cpp -o test_basic
./test_basic
```

## Mathematical Background / 数学背景

This library implements algorithms from elementary number theory, which is fundamental for:  
本库实现了初等数论中的算法，这对于以下领域至关重要：

- **Mathematical Olympiads** (IMO, USAMO, etc.)  
  **数学奥林匹克**（国际数学奥林匹克、美国数学奥林匹克等）
- **Competitive Programming** (ACM ICPC, Codeforces, etc.)  
  **竞赛编程**（ACM国际大学生程序设计竞赛、Codeforces等）
- **Cryptography** (RSA, Diffie-Hellman, etc.)  
  **密码学**（RSA、Diffie-Hellman等）
- **Computer Science** (algorithm design, computational complexity)  
  **计算机科学**（算法设计、计算复杂性）

## Contributing / 贡献指南

Contributions are welcome! Please feel free to submit a Pull Request.  
欢迎贡献！请随时提交Pull Request。

1. Fork the repository / 复刻仓库
2. Create your feature branch (`git checkout -b feature/amazing-feature`) / 创建功能分支
3. Commit your changes (`git commit -m 'Add some amazing feature'`) / 提交更改
4. Push to the branch (`git push origin feature/amazing-feature`) / 推送到分支
5. Open a Pull Request / 打开Pull Request

## License / 许可证

This project is licensed under the MIT License - see the LICENSE file for details.  
本项目采用MIT许可证 - 详见LICENSE文件。

## Acknowledgments / 致谢

- Created by Frontier for mathematical competition preparation  
  由Frontier为数学竞赛准备创建
- Inspired by classic number theory textbooks and competition problems  
  受经典数论教材和竞赛问题启发
- Thanks to the mathematical community for valuable feedback  
  感谢数学社区提供的宝贵反馈

## Contact / 联系

For questions or suggestions, please open an issue on GitHub.  
如有问题或建议，请在GitHub上提交issue。

---

*NumberNexus: Bridging the gap between mathematical theory and practical implementation.*  
*数论枢纽：连接数学理论与实际应用的桥梁。*
