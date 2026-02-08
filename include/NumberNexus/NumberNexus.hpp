/**
 * @file NumberNexus.hpp
 * @brief Main header file for NumberNexus - A Modern C++ Number Theory Library
 * @author Frontier
 * @date 2026
 * @license MIT
 * 
 * NumberNexus is a comprehensive C++ library for number theory algorithms,
 * designed for mathematical competitions and educational purposes.
 */

#pragma once

#include <cstdint>
#include <vector>
#include <numeric>
#include <algorithm>
#include <stdexcept>
#include <cmath>
#include <type_traits>
#include <iostream>
#include <limits>

namespace NumberNexus {

/**
 * @namespace NumberNexus
 * @brief Main namespace for all NumberNexus functionality
 */

// ============================================================================
// Basic Arithmetic Operations
// ============================================================================

/**
 * @brief Computes the greatest common divisor (GCD) of two integers
 * @tparam T Integer type
 * @param a First integer
 * @param b Second integer
 * @return GCD of a and b
 */
template<typename T>
T gcd(T a, T b) {
    static_assert(std::is_integral<T>::value, "gcd requires integer types");
    
    while (b != 0) {
        T temp = b;
        b = a % b;
        a = temp;
    }
    return a < 0 ? -a : a; // Ensure non-negative result
}

/**
 * @brief Computes the least common multiple (LCM) of two integers
 * @tparam T Integer type
 * @param a First integer
 * @param b Second integer
 * @return LCM of a and b
 * @throws std::overflow_error if the result would overflow
 */
template<typename T>
T lcm(T a, T b) {
    static_assert(std::is_integral<T>::value, "lcm requires integer types");
    
    if (a == 0 || b == 0) return 0;
    
    // Check for potential overflow
    T g = gcd(a, b);
    if (a / g > std::numeric_limits<T>::max() / b) {
        throw std::overflow_error("lcm would overflow");
    }
    
    return (a / g) * b;
}

/**
 * @brief Extended Euclidean Algorithm
 * @tparam T Integer type
 * @param a First integer
 * @param b Second integer
 * @param x Reference to store coefficient for a
 * @param y Reference to store coefficient for b
 * @return GCD of a and b
 */
template<typename T>
T extended_gcd(T a, T b, T& x, T& y) {
    static_assert(std::is_integral<T>::value, "extended_gcd requires integer types");
    
    if (b == 0) {
        x = 1;
        y = 0;
        return a < 0 ? -a : a;
    }
    
    T x1, y1;
    T g = extended_gcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

// ============================================================================
// Modular Arithmetic
// ============================================================================

/**
 * @brief Computes (base^exponent) mod modulus efficiently
 * @tparam T Integer type
 * @param base Base number
 * @param exponent Exponent
 * @param modulus Modulus
 * @return (base^exponent) mod modulus
 */
template<typename T>
T mod_pow(T base, T exponent, T modulus) {
    static_assert(std::is_integral<T>::value, "mod_pow requires integer types");
    
    if (modulus == 1) return 0;
    
    T result = 1;
    base %= modulus;
    
    while (exponent > 0) {
        if (exponent & 1) {
            result = (result * base) % modulus;
        }
        base = (base * base) % modulus;
        exponent >>= 1;
    }
    
    return result;
}

/**
 * @brief Computes modular inverse using extended Euclidean algorithm
 * @tparam T Integer type
 * @param a Number to find inverse for
 * @param modulus Modulus
 * @return Modular inverse of a mod modulus
 * @throws std::invalid_argument if inverse doesn't exist
 */
template<typename T>
T mod_inverse(T a, T modulus) {
    static_assert(std::is_integral<T>::value, "mod_inverse requires integer types");
    
    T x, y;
    T g = extended_gcd(a, modulus, x, y);
    
    if (g != 1) {
        throw std::invalid_argument("Modular inverse does not exist");
    }
    
    // Ensure result is positive
    return (x % modulus + modulus) % modulus;
}

/**
 * @brief Solves linear congruence ax ≡ b (mod m)
 * @tparam T Integer type
 * @param a Coefficient
 * @param b Right-hand side
 * @param m Modulus
 * @return Vector of all solutions modulo m
 */
template<typename T>
std::vector<T> solve_linear_congruence(T a, T b, T m) {
    static_assert(std::is_integral<T>::value, "solve_linear_congruence requires integer types");
    
    std::vector<T> solutions;
    
    T g = gcd(a, m);
    
    if (b % g != 0) {
        // No solutions
        return solutions;
    }
    
    // Reduce the congruence
    a /= g;
    b /= g;
    m /= g;
    
    // Find one solution
    T x0 = (mod_inverse(a, m) * b) % m;
    
    // Generate all solutions
    for (T k = 0; k < g; ++k) {
        solutions.push_back((x0 + k * m) % (m * g));
    }
    
    return solutions;
}

// ============================================================================
// Prime Numbers
// ============================================================================

/**
 * @brief Checks if a number is prime
 * @tparam T Integer type
 * @param n Number to check
 * @return true if prime, false otherwise
 */
template<typename T>
bool is_prime(T n) {
    static_assert(std::is_integral<T>::value, "is_prime requires integer types");
    
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    
    for (T i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) {
            return false;
        }
    }
    
    return true;
}

/**
 * @brief Generates all prime numbers up to n using Sieve of Eratosthenes
 * @tparam T Integer type
 * @param n Upper bound
 * @return Vector of primes ≤ n
 */
template<typename T>
std::vector<T> sieve_of_eratosthenes(T n) {
    static_assert(std::is_integral<T>::value, "sieve_of_eratosthenes requires integer types");
    
    if (n < 2) return {};
    
    std::vector<bool> is_prime_vec(n + 1, true);
    is_prime_vec[0] = is_prime_vec[1] = false;
    
    for (T i = 2; i * i <= n; ++i) {
        if (is_prime_vec[i]) {
            for (T j = i * i; j <= n; j += i) {
                is_prime_vec[j] = false;
            }
        }
    }
    
    std::vector<T> primes;
    for (T i = 2; i <= n; ++i) {
        if (is_prime_vec[i]) {
            primes.push_back(i);
        }
    }
    
    return primes;
}

/**
 * @brief Prime factorization of a number
 * @tparam T Integer type
 * @param n Number to factorize
 * @return Vector of prime factors with their exponents
 */
template<typename T>
std::vector<std::pair<T, T>> prime_factorization(T n) {
    static_assert(std::is_integral<T>::value, "prime_factorization requires integer types");
    
    std::vector<std::pair<T, T>> factors;
    
    if (n <= 1) return factors;
    
    // Handle 2 separately
    if (n % 2 == 0) {
        T count = 0;
        while (n % 2 == 0) {
            n /= 2;
            ++count;
        }
        factors.emplace_back(2, count);
    }
    
    // Check odd factors
    for (T i = 3; i * i <= n; i += 2) {
        if (n % i == 0) {
            T count = 0;
            while (n % i == 0) {
                n /= i;
                ++count;
            }
            factors.emplace_back(i, count);
        }
    }
    
    // If n is still greater than 1, it's a prime factor
    if (n > 1) {
        factors.emplace_back(n, 1);
    }
    
    return factors;
}

// ============================================================================
// Diophantine Equations
// ============================================================================

/**
 * @brief Solves linear Diophantine equation ax + by = c
 * @tparam T Integer type
 * @param a Coefficient of x
 * @param b Coefficient of y
 * @param c Constant term
 * @param x Reference to store solution for x
 * @param y Reference to store solution for y
 * @return true if solution exists, false otherwise
 */
template<typename T>
bool solve_diophantine(T a, T b, T c, T& x, T& y) {
    static_assert(std::is_integral<T>::value, "solve_diophantine requires integer types");
    
    T g = gcd(a, b);
    
    if (c % g != 0) {
        return false;
    }
    
    // Find particular solution using extended Euclidean algorithm
    T x0, y0;
    extended_gcd(a, b, x0, y0);
    
    // Scale to get solution for c
    T factor = c / g;
    x = x0 * factor;
    y = y0 * factor;
    
    return true;
}

/**
 * @brief Finds all solutions to ax + by = c within given bounds
 * @tparam T Integer type
 * @param a Coefficient of x
 * @param b Coefficient of y
 * @param c Constant term
 * @param x_min Minimum x value
 * @param x_max Maximum x value
 * @param y_min Minimum y value
 * @param y_max Maximum y value
 * @return Vector of solution pairs (x, y)
 */
template<typename T>
std::vector<std::pair<T, T>> find_all_diophantine_solutions(
    T a, T b, T c, 
    T x_min, T x_max, 
    T y_min, T y_max) {
    
    static_assert(std::is_integral<T>::value, "find_all_diophantine_solutions requires integer types");
    
    std::vector<std::pair<T, T>> solutions;
    
    T x0, y0;
    if (!solve_diophantine(a, b, c, x0, y0)) {
        return solutions;
    }
    
    T g = gcd(a, b);
    T dx = b / g;
    T dy = -a / g;
    
    // Find k range that keeps x and y within bounds
    T k_min_x = std::ceil(static_cast<double>(x_min - x0) / dx);
    T k_max_x = std::floor(static_cast<double>(x_max - x0) / dx);
    
    T k_min_y = std::ceil(static_cast<double>(y_min - y0) / dy);
    T k_max_y = std::floor(static_cast<double>(y_max - y0) / dy);
    
    T k_min = std::max(k_min_x, k_min_y);
    T k_max = std::min(k_max_x, k_max_y);
    
    for (T k = k_min; k <= k_max; ++k) {
        T x = x0 + k * dx;
        T y = y0 + k * dy;
        
        if (x >= x_min && x <= x_max && y >= y_min && y <= y_max) {
            solutions.emplace_back(x, y);
        }
    }
    
    return solutions;
}

// ============================================================================
// Chinese Remainder Theorem
// ============================================================================

/**
 * @brief Solves system of congruences using Chinese Remainder Theorem
 * @tparam T Integer type
 * @param remainders Vector of remainders
 * @param moduli Vector of moduli
 * @return Solution modulo product of all moduli
 * @throws std::invalid_argument if moduli are not pairwise coprime
 */
template<typename T>
T chinese_remainder_theorem(const std::vector<T>& remainders, 
                           const std::vector<T>& moduli) {
    static_assert(std::is_integral<T>::value, "chinese_remainder_theorem requires integer types");
    
    if (remainders.size() != moduli.size()) {
        throw std::invalid_argument("Remainders and moduli must have same size");
    }
    
    T n = moduli.size();
    T prod = 1;
    
    for (T m : moduli) {
        prod *= m;
    }
    
    T result = 0;
    
    for (T i = 0; i < n; ++i) {
        T p = prod / moduli[i];
        result += remainders[i] * mod_inverse(p, moduli[i]) * p;
        result %= prod;
    }
    
    return result;
}

// ============================================================================
// Number Theory Functions
// ============================================================================

/**
 * @brief Euler's totient function φ(n)
 * @tparam T Integer type
 * @param n Input number
 * @return φ(n) - number of integers ≤ n that are coprime to n
 */
template<typename T>
T euler_totient(T n) {
    static_assert(std::is_integral<T>::value, "euler_totient requires integer types");
    
    if (n <= 0) return 0;
    
    T result = n;
    auto factors = prime_factorization(n);
    
    for (const auto& factor : factors) {
        result -= result / factor.first;
    }
    
    return result;
}

/**
 * @brief Divisor function σ_k(n)
 * @tparam T Integer type
 * @param n Input number
 * @param k Exponent
 * @return Sum of k-th powers of divisors of n
 */
template<typename T>
T divisor_function(T n, T k) {
    static_assert(std::is_integral<T>::value, "divisor_function requires integer types");
    
    if (n <= 0) return 0;
    
    auto factors = prime_factorization(n);
    T result = 1;
    
    for (const auto& factor : factors) {
        T sum = 0;
        T power = 1;
        
        for (T i = 0; i <= factor.second; ++i) {
            sum += power;
            power *= factor.first;
        }
        
        result *= sum;
    }
    
    return result;
}

/**
 * @brief Möbius function μ(n)
 * @tparam T Integer type
 * @param n Input number
 * @return μ(n)
 */
template<typename T>
T mobius_function(T n) {
    static_assert(std::is_integral<T>::value, "mobius_function requires integer types");
    
    if (n <= 0) return 0;
    
    auto factors = prime_factorization(n);
    
    // Check for square factors
    for (const auto& factor : factors) {
        if (factor.second > 1) {
            return 0;
        }
    }
    
    // μ(n) = (-1)^k where k is number of distinct prime factors
    return (factors.size() % 2 == 0) ? 1 : -1;
}

// ============================================================================
// Utility Functions
// ============================================================================

/**
 * @brief Checks if two numbers are coprime
 * @tparam T Integer type
 * @param a First number
 * @param b Second number
 * @return true if gcd(a, b) = 1, false otherwise
 */
template<typename T>
bool are_coprime(T a, T b) {
    return gcd(a, b) == 1;
}

/**
 * @brief Computes factorial of n modulo m
 * @tparam T Integer type
 * @param n Input number
 * @param m Modulus
 * @return n! mod m
 */
template<typename T>
T factorial_mod(T n, T m) {
    static_assert(std::is_integral<T>::value, "factorial_mod requires integer types");
    
    if (n >= m) return 0; // Wilson's theorem
    
    T result = 1;
    for (T i = 2; i <= n; ++i) {
        result = (result * i) % m;
    }
    return result;
}

/**
 * @brief Computes binomial coefficient C(n, k) modulo m
 * @tparam T Integer type
 * @param n Total items
 * @param k Items to choose
 * @param m Modulus
 * @return C(n, k) mod m
 */
template<typename T>
T binomial_mod(T n, T k, T m) {
    static_assert(std::is_integral<T>::value, "binomial_mod requires integer types");
    
    if (k < 0 || k > n) return 0;
    if (k == 0 || k == n) return 1;
    
    // Use Lucas theorem for prime modulus
    if (is_prime(m)) {
        T result = 1;
        while (n > 0 || k > 0) {
            T ni = n % m;
            T ki = k % m;
            
            if (ki > ni) return 0;
            
            // Compute C(ni, ki) mod m
            T comb = 1;
            for (T i = 1; i <= ki; ++i) {
                comb = (comb * (ni - ki + i)) % m;
                comb = (comb * mod_inverse(i, m)) % m;
            }
            result = (result * comb) % m;
            
            n /= m;
            k /= m;
        }
        return result;
    }
    
    // For non-prime modulus, use simple computation (may be slow for large numbers)
    k = std::min(k, n - k);
    T result = 1;
    
    for (T i = 1; i <= k; ++i) {
        result = (result * (n - k + i)) % m;
        result = (result * mod_inverse(i, m)) % m;
    }
    
    return result;
}

} // namespace NumberNexus
