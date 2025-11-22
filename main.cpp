#include <iostream>
#include <vector>

#include "finite_field_arithmetic.h"
#include "prefix_matching.h"
#include "sorting.h"
#include "sign_vectors.h"
#include "output.h"
#include "degree_counting.h"

using std::vector;
using FunctionPairs = vector<std::pair<vector<vector<int>>, vector<vector<int>>>>;

// Create the giant lists of all F0's and F1's, and then sort them
std::pair<vector<vector<int>>, vector<vector<int>>> sorted_F0_and_F1(int p, bool verbose = false) {
    auto [M0, M1] = lagrange_matrices(p);

    auto F0 = multiply_by_sign_vectors(p, M0);
    auto F1 = multiply_by_sign_vectors(p, M1);

    if (verbose) {
        std::cout << "Collected polynomials" << std::endl;
    }

    tbb_parallel_sort(F0);
    tbb_parallel_sort(F1);

    if (verbose) {
        std::cout << "Sorted polynomials" << std::endl;
    }

    return {F0, F1};
}

// essentially just taking the MatchingResult and grabbing the data in each range
FunctionPairs minimal_polynomials(int p) {
    auto [F0, F1] = sorted_F0_and_F1(p);

    const auto [prefix_length, matches] = maximal_prefix_matching(F0, F1);
    long total = 0;

    FunctionPairs function_pairs;
    for (auto match : matches) {
        auto [r0, r1] = match;
        vector<vector<int>> f0_list, f1_list;

        for (long i = r0.start; i < r0.end; ++i) {
            f0_list.push_back(F0[i]);
        }

        for (long i = r1.start; i < r1.end; ++i) {
            f1_list.push_back(F1[i]);
        }
        function_pairs.emplace_back(f0_list, f1_list);
    }

    return function_pairs;
}

/* Quick and dirty way to get degree count data.
 * output.cpp could be expanded with methods related to degree_counts as well,
 * but we have no need for the time being
 */
void print_degree_counts(int p) {
    auto [F0, F1] = sorted_F0_and_F1(p);
    const auto [level, counts] = count_degrees(F0, F1);
    const int maximum_degree = (p - 1) / 2 - 1;
    std::cout << "p = " << p << std::endl;
    std::cout << "deg <= " << maximum_degree << ": " << F1.size() * F0.size() << std::endl;
    for (int i = 0; i < counts.size(); ++i) {
        std::cout << "deg <= " << maximum_degree - (i + 1) << ": " << counts[i] << std::endl;
    }
}

int main() {
    const vector<int> primes = {61};
    for (auto prime : primes) {
        if (prime > 13 && prime % 4 != 3) {
            // If we want to save function pairs:
            /*
            const std::string filename = "output/" + std::to_string(prime) + ".json";
            const auto function_pairs =  minimal_polynomials(prime);
            save_function_pairs(function_pairs, filename);
            */
            // If we want to print degree counts
            print_degree_counts(prime);
        }
    }
}