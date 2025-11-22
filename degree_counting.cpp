//
// Created by Noah Kupinsky on 10/5/25.
//

#include "prefix_matching.h"
#include "degree_counting.h"

using std::vector;
using std::optional;
using RangePair = std::pair<Range, Range>;
using RangePairVector = vector<RangePair>;

// Combine two DegreeCounts into one whose base_level is the min of the two
DegreeCount DegreeCount::operator+(const DegreeCount& other) const {
    const DegreeCount lower = this->base_level <= other.base_level ? *this : other;
    const DegreeCount higher = this->base_level <= other.base_level ? other : *this;
    vector new_counts(lower.counts);
    const int offset = higher.base_level - lower.base_level;
    for (int i = 0; i < higher.counts.size(); ++i) {
        if (i + offset < new_counts.size()) {
            new_counts[i + offset] += higher.counts[i];
        } else {
            new_counts.push_back(higher.counts[i]);
        }
    }
    return {lower.base_level, new_counts};
}

optional<std::pair<MatchingResult, DegreeCount>> count_degrees_recursive(
    vector<vector<int>>& A, vector<vector<int>>& B,
    Range range_A, Range range_B, int level
) {
    if (level >= A[0].size())
        return std::nullopt;

    int maximum_prefix_length = level;
    RangePairVector maximal_matches;

    RangePairVector all_matches = matching_blocks(A, B, range_A, range_B, level);

    long initial_level_count = 0;
    for (RangePair match : all_matches) {
        initial_level_count += (match.first.start - match.first.end) * (match.second.start - match.second.end);
    }

    DegreeCount dc = {level, {initial_level_count}};

    for (RangePair match : all_matches) {
        int prefix_length = level + 1;
        RangePairVector new_matches{match};

        optional<std::pair<MatchingResult, DegreeCount>> further_data = count_degrees_recursive(
            A, B,
            match.first, match.second, level + 1
        );
        if (further_data) {
            auto [new_prefix_length, new_matches] = further_data->first;
            prefix_length = new_prefix_length;
            dc = dc + further_data->second;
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

    return std::pair(MatchingResult{maximum_prefix_length,maximal_matches}, dc);
}

DegreeCount count_degrees(vector<vector<int>>& A, vector<vector<int>>& B) {
    auto range_A = Range{0, static_cast<long>(A.size())};
    auto range_B = Range{0, static_cast<long>(B.size())};

    optional<std::pair<MatchingResult, DegreeCount>> results = count_degrees_recursive(A, B, range_A, range_B, 0);

    if (results)
        return results->second;

    return {0, {0}};
}
