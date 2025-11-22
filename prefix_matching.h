//
// Created by Noah Kupinsky on 7/17/25.
//

#ifndef PREFIX_MATCHING_H
#define PREFIX_MATCHING_H

#include <vector>
#include <optional>

struct Range {
    long start;
    long end;
};

struct MatchingResult {
    int prefix_length;
    std::vector<std::pair<Range, Range>> matches;
};

/* traverse list at specified level until you get to a different coefficient value
 * takes larger and larger steps until it oversteps, then smaller steps, etc.
 */
long next_block(long idx, long end, int level, const std::vector<std::vector<int>>& list);

/* Find all pairs of ranges with coefficient matches up to this level
 */
std::vector<std::pair<Range, Range>> matching_blocks(
    std::vector<std::vector<int>>& A, std::vector<std::vector<int>>& B, Range range_A, Range range_B, int level
);

// return the MatchingResult containing all pairs of ranges at the maximum level of matching
MatchingResult maximal_prefix_matching(std::vector<std::vector<int>>& A, std::vector<std::vector<int>>& B);

#endif // PREFIX_MATCHING_H
