//
// Created by Noah Kupinsky on 7/17/25.
//

#ifndef SIGN_VECTORS_H
#define SIGN_VECTORS_H

#include <vector>

// Returns element-wise sum of two vectors modulo p
std::vector<int> vector_sum(int p, const std::vector<int>& a, const std::vector<int>& b);

// Returns negation of each element in each vector in the matrix modulo p
std::vector<std::vector<int>> negative_matrix(int p, const std::vector<std::vector<int>>& M);

/* Given two vectors of vectors modulo p, computes A + B
 * That is, it returns {a + b | a in A, b in B}
 */
std::vector<std::vector<int>> setwise_sum(int p, const std::vector<std::vector<int>>& A, const std::vector<std::vector<int>>& B);

/* M has rows of some length m. Let E_m be the set of all 2^m sign vectors of length m. This function
 * returns {Me : e in E}. That is, a list of the image of every sign vector under M
 * Basic idea: Fix a prime p. Let f(M) = multiply_by_sign_vectors(p, M). Let X @ Y = setwise_sum(p, X, Y)
 * If A, B are two matrices, we denote the block matrix of A then B by [A B]
 * Then, f([A B]) = f(A) @ f(B).
 */
std::vector<std::vector<int>> multiply_by_sign_vectors(int p, const std::vector<std::vector<int>>& M);



#endif //SIGN_VECTORS_H
