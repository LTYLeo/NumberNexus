/**
 * @file test_basic.cpp
 * @brief Basic tests for NumberNexus library
 */

#include <iostream>
#include <cassert>
#include "../include/NumberNexus/NumberNexus.hpp"

using namespace NumberNexus;

void test_gcd() {
    std::cout << "Testing gcd()... ";
    
    assert(gcd(12, 18) == 6);
    assert(gcd(17, 5) == 1);
    assert(gcd(0, 5) == 5);
    assert(gcd(5, 0) == 5);
    assert(gcd(-12, 18) == 6);
    assert(gcd(12, -18) == 6);
    assert(gcd(0, 0) == 0);
    
    std::cout << "PASSED\n";
}

void test_lcm() {
    std::cout << "Testing lcm()... ";
    
    assert(lcm(12, 18) == 36);
    assert(lcm(17, 5) == 85);
    assert(lcm(0, 5) == 0);
    assert(lcm(5, 0) == 0);
    
    std::cout << "PASSED\n";
}

void test_extended_gcd() {
    std::cout << "Testing extended_gcd()... ";
    
    int x, y;
    assert(extended_gcd(12, 18, x, y) == 6);
    assert(12*x + 18*y == 6);
    
    assert(extended_gcd(17, 5, x, y) == 1);
    assert(17*x + 5*y == 1);
    
    std::cout << "PASSED\n";
}

void test_mod_pow() {
    std::cout << "Testing mod_pow()... ";
    
    assert(mod_pow(2, 10, 1000) == 24);
    assert(mod_pow(3, 5, 7) == 5);
    assert(mod_pow(5, 0, 7) == 1);
    assert(mod_pow(2, 100, 13) == 3);
    
    std::cout << "PASSED\n";
}

void test_mod_inverse() {
    std::cout << "Testing mod_inverse()... ";
    
    assert(mod_inverse(3, 7) == 5);  // 3*5 ≡ 1 mod 7
    assert(mod_inverse(5, 11) == 9); // 5*9 ≡ 1 mod 11
    
    std::cout << "PASSED\n";
}

void test_is_prime() {
    std::cout << "Testing is_prime()... ";
    
    assert(is_prime(2) == true);
    assert(is_prime(3) == true);
    assert(is_prime(17) == true);
    assert(is_prime(4) == false);
    assert(is_prime(9) == false);
    assert(is_prime(1) == false);
    assert(is_prime(0) == false);
    
    std::cout << "PASSED\n";
}

void test_sieve_of_eratosthenes() {
    std::cout << "Testing sieve_of_eratosthenes()... ";
    
    auto primes = sieve_of_eratosthenes(30);
    std::vector<int> expected = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29};
    assert(primes == expected);
    
    primes = sieve_of_eratosthenes(1);
    assert(primes.empty());
    
    std::cout << "PASSED\n";
}

void test_prime_factorization() {
    std::cout << "Testing prime_factorization()... ";
    
    auto factors = prime_factorization(60);
    // 60 = 2^2 * 3^1 * 5^1
    assert(factors.size() == 3);
    assert(factors[0].first == 2 && factors[0].second == 2);
    assert(factors[1].first == 3 && factors[1].second == 1);
    assert(factors[2].first == 5 && factors[2].second == 1);
    
    factors = prime_factorization(17);
    assert(factors.size() == 1);
    assert(factors[0].first == 17 && factors[0].second == 1);
    
    std::cout << "PASSED\n";
}

void test_solve_diophantine() {
    std::cout << "Testing solve_diophantine()... ";
    
    int x, y;
    assert(solve_diophantine(3, 5, 7, x, y) == true);
    assert(3*x + 5*y == 7);
    
    assert(solve_diophantine(6, 9, 10, x, y) == false); // gcd(6,9)=3, 10 not divisible by 3
    
    std::cout << "PASSED\n";
}

void test_chinese_remainder_theorem() {
    std::cout << "Testing chinese_remainder_theorem()... ";
    
    std::vector<int> remainders = {2, 3, 2};
    std::vector<int> moduli = {3, 5, 7};
    int result = chinese_remainder_theorem(remainders, moduli);
    assert(result % 3 == 2);
    assert(result % 5 == 3);
    assert(result % 7 == 2);
    
    std::cout << "PASSED\n";
}

void test_euler_totient() {
    std::cout << "Testing euler_totient()... ";
    
    assert(euler_totient(1) == 1);
    assert(euler_totient(2) == 1);
    assert(euler_totient(3) == 2);
    assert(euler_totient(4) == 2);
    assert(euler_totient(5) == 4);
    assert(euler_totient(6) == 2);
    assert(euler_totient(7) == 6);
    assert(euler_totient(8) == 4);
    assert(euler_totient(9) == 6);
    assert(euler_totient(10) == 4);
    
    std::cout << "PASSED\n";
}

void test_mobius_function() {
    std::cout << "Testing mobius_function()... ";
    
    assert(mobius_function(1) == 1);
    assert(mobius_function(2) == -1);
    assert(mobius_function(3) == -1);
    assert(mobius_function(4) == 0);  // 2^2
    assert(mobius_function(5) == -1);
    assert(mobius_function(6) == 1);  // 2*3
    assert(mobius_function(7) == -1);
    assert(mobius_function(8) == 0);  // 2^3
    assert(mobius_function(9) == 0);  // 3^2
    assert(mobius_function(10) == 1); // 2*5
    
    std::cout << "PASSED\n";
}

int main() {
    std::cout << "=== NumberNexus Library Tests ===\n\n";
    
    test_gcd();
    test_lcm();
    test_extended_gcd();
    test_mod_pow();
    test_mod_inverse();
    test_is_prime();
    test_sieve_of_eratosthenes();
    test_prime_factorization();
    test_solve_diophantine();
    test_chinese_remainder_theorem();
    test_euler_totient();
    test_mobius_function();
    
    std::cout << "\n=== All tests PASSED! ===\n";
    return 0;
}