//
// Created by Noah Kupinsky on 7/18/25.
//

#include <vector>
#include <sstream>
#include <nlohmann/json.hpp>
#include <fstream>

#include "output.h"

using json = nlohmann::json;
using std::vector;
using std::string;
using FunctionPairs = vector<std::pair<vector<vector<int>>, vector<vector<int>>>>;
using FunctionStringPairs = vector<std::pair<vector<string>, vector<string>>>;

// Returns the polynomial (I believe) how SageMath would
string polynomial_to_string(const vector<int>& coeffs) {
    std::ostringstream oss;
    bool first = true;
    int degree = static_cast<int>(coeffs.size()) - 1;

    for (int i = 0; i <= degree; ++i) {
        int coeff = coeffs[i];
        int exp = degree - i;

        if (coeff == 0) continue;

        if (!first) {
            oss << " + ";
        }

        if (exp == 0) {
            oss << coeff;
        } else if (exp == 1) {
            if (coeff == 1)
                oss << "x";
            else
                oss << coeff << "*x";
        } else {
            if (coeff == 1)
                oss << "x^" << exp;
            else
                oss << coeff << "*x^" << exp;
        }

        first = false;
    }

    if (first) return "0"; // all coeffs were zero
    return oss.str();
}

void save_function_pairs(const FunctionPairs& function_pairs, const string& filename) {
    FunctionStringPairs function_string_pairs;

    for (auto function_pair : function_pairs) {
        vector<string> f0_list, f1_list;

        for (auto f0 : function_pair.first) {
            f0_list.push_back(polynomial_to_string(f0));
        }

        for (auto f1 : function_pair.second) {
            f1_list.push_back(polynomial_to_string(f1));
        }

        function_string_pairs.emplace_back(f0_list, f1_list);
    }

    json j;
    for (const auto& [a, b] : function_string_pairs) {
        j.push_back({{"f0", a}, {"f1", b}});
    }

    std::ofstream file(filename);
    file << j.dump(2);
}