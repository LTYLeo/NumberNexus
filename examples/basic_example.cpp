/**
 * @file basic_example.cpp
 * @brief Basic examples demonstrating NumberNexus library usage
 */

#include <iostream>
#include <vector>
#include "../include/NumberNexus/NumberNexus.hpp"

using namespace NumberNexus;

int main() {
    std::cout << "=== NumberNexus Library Examples ===\n\n";
    
    // Example 1: Basic GCD and LCM
    std::cout << "1. Basic GCD and LCM:\n";
    std::cout << "   gcd(12, 18) = " << gcd(12, 18) << "\n";
    std::cout << "   lcm(12, 18) = " << lcm(12, 18) << "\n";
    std::cout << "   gcd(17, 5) = " << gcd(17, 5) << "\n";
    std::cout << "   lcm(17, 5) = " << lcm(17, 5) << "\n\n";
    
    // Example 2: Extended Euclidean Algorithm
    std::cout << "2. Extended Euclidean Algorithm:\n";
    int x, y;
    int g = extended_gcd(12, 18, x, y);
    std::cout << "   extended_gcd(12, 18): gcd = " << g 
              << ", coefficients: x = " << x << ", y = " << y << "\n";
    std::cout << "   Verification: 12*" << x << " + 18*" << y << " = " 
              << 12*x + 18*y << "\n\n";
    
    // Example 3: Modular Arithmetic
    std::cout << "3. Modular Arithmetic:\n";
    std::cout << "   mod_pow(2, 10, 1000) = " << mod_pow(2, 10, 1000) << "\n";
    std::cout << "   mod_inverse(3, 7) = " << mod_inverse(3, 7) << "\n";
    std::cout << "   Verification: 3 * " << mod_inverse(3, 7) << " mod 7 = " 
              << (3 * mod_inverse(3, 7)) % 7 << "\n\n";
    
    // Example 4: Prime Numbers
    std::cout << "4. Prime Numbers:\n";
    std::cout << "   is_prime(17) = " << (is_prime(17) ? "true" : "false") << "\n";
    std::cout << "   is_prime(25) = " << (is_prime(25) ? "true" : "false") << "\n";
    
    auto primes = sieve_of_eratosthenes(30);
    std::cout << "   Primes up to 30: ";
    for (size_t i = 0; i < primes.size(); ++i) {
        std::cout << primes[i];
        if (i < primes.size() - 1) std::cout << ", ";
    }
    std::cout << "\n\n";
    
    // Example 5: Prime Factorization
    std::cout << "5. Prime Factorization:\n";
    auto factors = prime_factorization(60);
    std::cout << "   Prime factorization of 60: ";
    for (size_t i = 0; i < factors.size(); ++i) {
        std::cout << factors[i].first << "^" << factors[i].second;
        if (i < factors.size() - 1) std::cout << " * ";
    }
    std::cout << "\n\n";
    
    // Example 6: Diophantine Equations
    std::cout << "6. Diophantine Equations:\n";
    int a = 3, b = 5, c = 7;
    if (solve_diophantine(a, b, c, x, y)) {
        std::cout << "   Solution to " << a << "x + " << b << "y = " << c 
                  << ": x = " << x << ", y = " << y << "\n";
        std::cout << "   Verification: " << a << "*" << x << " + " << b << "*" << y 
                  << " = " << a*x + b*y << "\n";
    }
    std::cout << "\n";
    
    // Example 7: Chinese Remainder Theorem
    std::cout << "7. Chinese Remainder Theorem:\n";
    std::vector<int> remainders = {2, 3, 2};
    std::vector<int> moduli = {3, 5, 7};
    int result = chinese_remainder_theorem(remainders, moduli);
    std::cout << "   System: x ≡ 2 (mod 3), x ≡ 3 (mod 5), x ≡ 2 (mod 7)\n";
    std::cout << "   Solution: x = " << result << "\n";
    std::cout << "   Verification: " << result << " mod 3 = " << result % 3 
              << ", mod 5 = " << result % 5 << ", mod 7 = " << result % 7 << "\n\n";
    
    // Example 8: Euler's Totient Function
    std::cout << "8. Euler's Totient Function:\n";
    std::cout << "   φ(10) = " << euler_totient(10) << "\n";
    std::cout << "   φ(15) = " << euler_totient(15) << "\n";
    std::cout << "   φ(17) = " << euler_totient(17) << "\n\n";
    
    // Example 9: Möbius Function
    std::cout << "9. Möbius Function:\n";
    std::cout << "   μ(1) = " << mobius_function(1) << "\n";
    std::cout << "   μ(2) = " << mobius_function(2) << "\n";
    std::cout << "   μ(4) = " << mobius_function(4) << "\n";
    std::cout << "   μ(6) = " << mobius_function(6) << "\n";
    std::cout << "   μ(9) = " << mobius_function(9) << "\n\n";
    
    // Example 10: Binomial Coefficient Modulo
    std::cout << "10. Binomial Coefficient Modulo:\n";
    std::cout << "   C(5, 2) mod 7 = " << binomial_mod(5, 2, 7) << "\n";
    std::cout << "   C(10, 3) mod 13 = " << binomial_mod(10, 3, 13) << "\n";
    
    std::cout << "\n=== End of Examples ===\n";
    
    return 0;
}