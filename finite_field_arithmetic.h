//
// Created by Noah Kupinsky on 7/17/25.
//

#ifndef FINITE_FIELD_ARITHMETIC_H
#define FINITE_FIELD_ARITHMETIC_H

#include <vector>
#include <utility>

// Computes (base^exp) % p
int mod_pow(int base, int exp, int p);

// Computes (a * b) % p
int mod_mul(int a, int b, int p);

// Finds a primitive root modulo p
int multiplicative_generator(int p);

// Computes a primitive n-th root of unity mod p
int primitive_nth_root(int p, int n);

/* Returns Lagrange interpolation matrices M0 and M1
 * These M0 and M1 are what get fed into multiply_by_sign_vectors
 * to form F0 and F1
 */
std::pair<std::vector<std::vector<int>>, std::vector<std::vector<int>>> lagrange_matrices(int p);

#endif //FINITE_FIELD_ARITHMETIC_H
