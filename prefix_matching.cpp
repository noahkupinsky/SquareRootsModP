//
// Created by Noah Kupinsky on 7/17/25.
//

#include "prefix_matching.h"
#include <vector>
#include <future>
#include <iostream>
#include <thread>
#include <random>
#include <optional>

using std::vector;
using std::optional;
using RangePair = std::pair<Range, Range>;
using RangePairVector = vector<RangePair>;

long next_block(long idx, const long end, const int level, const vector<vector<int>>& list) {
    const int prev_block = list[idx][level];
    long step_size = 1;
    while (idx != end && list[idx][level] == prev_block) {
        const long new_idx = idx + step_size;
        if (new_idx > end || list[new_idx - 1][level] != prev_block) {  //we went too far
            step_size /= 2;
        } else {
            step_size *= 2;
            idx = new_idx;
        }
    }

    return idx;
}

RangePairVector matching_blocks(
vector<vector<int>>& A, vector<vector<int>>& B,
    Range range_A, Range range_B, int level
) {
    RangePairVector matches;

    long a = range_A.start;
    long b = range_B.start;

    while (a < range_A.end && b < range_B.end) {
        if (A[a][level] == B[b][level]) {
            // found a match, both go to next block and add pair
            long next_a = next_block(a, range_A.end, level, A);
            long next_b = next_block(b, range_B.end, level, B);

            std::pair new_match = std::make_pair(
                Range{a, next_a},
                Range{b, next_b}
            );

            matches.push_back(new_match);

            a = next_a;
            b = next_b;
        } else if (A[a][level] < B[b][level]) {
            a = next_block(a, range_A.end, level, A);
        } else {
            b = next_block(b, range_B.end, level, B);
        }
    }

    return matches;
}

optional<MatchingResult> maximal_prefix_matching_recursive(
    vector<vector<int>>& A, vector<vector<int>>& B,
    Range range_A, Range range_B, int level
) {
    if (level >= A[0].size())
        return std::nullopt;

    int maximum_prefix_length = level;
    RangePairVector maximal_matches;

    RangePairVector all_matches = matching_blocks(A, B, range_A, range_B, level);

    for (RangePair match : all_matches) {
        int prefix_length = level + 1;
        RangePairVector new_matches{match};

        optional<MatchingResult> further_matches = maximal_prefix_matching_recursive(
            A, B,
            match.first, match.second, level + 1
        );

        if (further_matches) {
            prefix_length = further_matches->prefix_length;
            new_matches = further_matches->matches;
        }

        if (prefix_length > maximum_prefix_length) {
            maximum_prefix_length = prefix_length;
            maximal_matches = new_matches;
        } else if (prefix_length == maximum_prefix_length) {
            maximal_matches.insert(maximal_matches.end(), new_matches.begin(), new_matches.end());
        }
    }

    if (maximal_matches.empty())
        return std::nullopt;

    return MatchingResult{
        maximum_prefix_length,
        maximal_matches
    };
}

MatchingResult maximal_prefix_matching(vector<vector<int>>& A, vector<vector<int>>& B) {
    auto range_A = Range{0, static_cast<long>(A.size())};
    auto range_B = Range{0, static_cast<long>(B.size())};

    optional<MatchingResult> result = maximal_prefix_matching_recursive(A, B, range_A, range_B, 0);

    if (result)
        return *result;

    // if no matching happened, all pairs fail equally, and we return everything, with 0 prefix
    return MatchingResult{0, vector{std::make_pair(range_A, range_B)}};
}