//
// Created by Noah Kupinsky on 7/18/25.
//

#ifndef OUTPUT_H
#define OUTPUT_H

#include <vector>

// Writes pairs of functions to a json
void save_function_pairs(
    const std::vector<std::pair<std::vector<std::vector<int>>, std::vector<std::vector<int>>>>& function_pairs,
    const std::string& filename);

#endif //OUTPUT_H
