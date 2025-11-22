//
// Created by Noah Kupinsky on 7/17/25.
//

#include "sign_vectors.h"
#include <future>
#include <thread>

using std::vector;

vector<int> vector_sum(const int p, const vector<int>& a, const vector<int>& b) {
    vector<int> result(a.size());
    for (size_t i = 0; i < a.size(); ++i)
        result[i] = (a[i] + b[i]) % p;
    return result;
}

vector<vector<int>> negative_matrix(const int p, const vector<vector<int>>& M) {
    vector<vector<int>> result(M.size());
    for (size_t i = 0; i < M.size(); ++i) {
        vector<int> column(M[i].size());
        for (size_t j = 0; j < M[i].size(); ++j)
            column[j] = p - M[i][j];
        result[i] = column;
    }
    return result;
}

vector<vector<int>> setwise_sum(const int p, const vector<vector<int>>& A, const vector<vector<int>>& B) {
    const size_t total = A.size() * B.size();
    vector<vector<int>> result(total);

    const size_t num_threads = std::thread::hardware_concurrency();  // or pick a fixed number
    const size_t block_size = (total + num_threads - 1) / num_threads;

    std::vector<std::future<void>> futures;

    for (size_t t = 0; t < num_threads; ++t) {
        size_t start = t * block_size;
        size_t end = std::min(start + block_size, total);

        futures.push_back(std::async(std::launch::async, [start, end, &A, &B, &result, p]() {
            const size_t b_size = B.size();
            for (size_t idx = start; idx < end; ++idx) {
                const size_t i = idx / b_size;
                const size_t j = idx % b_size;
                result[idx] = vector_sum(p, A[i], B[j]);
            }
        }));
    }

    for (auto& fut : futures)
        fut.get();

    return result;
}

vector<vector<int>> multiply_by_sign_vectors(const int p, const vector<vector<int>>& M) {
    const size_t q = M.size();

    if (q == 1) {
        return vector({M[0], negative_matrix(p, M)[0]});
    }

    const auto left_columns = static_cast<std::ptrdiff_t>(q / 2);
    const vector M_left(M.begin(), M.begin() + left_columns);
    const vector M_right(M.begin() + left_columns, M.end());

    // Spawn recursive calls in parallel
    auto left_future = std::async(std::launch::async, multiply_by_sign_vectors, p, M_left);
    auto right_future = std::async(std::launch::async, multiply_by_sign_vectors, p,  M_right);

    // Wait for them to finish and collect results
    const vector<vector<int>> left_sign_products = left_future.get();
    const vector<vector<int>> right_sign_products = right_future.get();

    return setwise_sum(p, left_sign_products, right_sign_products);
}
