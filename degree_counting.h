//
// Created by Noah Kupinsky on 10/5/25.
//

#ifndef DEGREE_COUNTING_H
#define DEGREE_COUNTING_H

#include <utility>
#include <vector>

// NOTE THE "AT MOST" BELOW. THESE ARE CUMULATIVE COUNTS

/* Data object for count_degrees with smart + operator.
 * If we match at level n, then we have degree at most (p - 1)/2 - (n + 1)
 * If we have an object {n, [x1, x2, ..., xm]}, that is saying that there are
 * x1 polynomials with degree at most (p - 1) / 2 - (n + 1),
 * x2 polynomials with degree at most (p - 1) / 2 - (n + 2),
 * ...
 * xm polynomials with degree at most (p - 1) / 2 - (n + m)
 */
class DegreeCount {
public:
    // Public fields as requested
    int base_level;
    std::vector<long> counts;

    // Constructors
    DegreeCount() = default;
    DegreeCount(int base_level, std::vector<long> counts) : base_level(base_level), counts(std::move(counts)) {}

    // Addition operator (implementation left to you)
    DegreeCount operator+(const DegreeCount& other) const;
};

/* Performs an almost identical series of operations to maximal_prefix_matching,
 * but at each step has DegreeCount objects keeping track of extra data.
 * Currently only returns DegreeCount obj and does nothing with the MatchingResult data.
 *
 * count_degrees and maximal_prefix_matching could likely both be made via first making
 * one general HOF traversal function, and then passing it tailored functionality.
 * This is beyond what we need this program for, for the time being.
 */
DegreeCount count_degrees(std::vector<std::vector<int>>& A, std::vector<std::vector<int>>& B);

#endif //DEGREE_COUNTING_H
