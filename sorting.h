//
// Created by Noah Kupinsky on 7/17/25.
//

#ifndef RADIX_SORT_H
#define RADIX_SORT_H

#include <vector>

// Good ol' radix sort
void radix_sort(int p, std::vector<std::vector<int>>& list);

/* We are not at the point where a well optimized
 * O(n log(n)) sorting algorithm is slower than our O(n) radix.
 * (As far as I understand) tbb is often faster bc it
 * makes much better use of parallelization.
 */
void tbb_parallel_sort(std::vector<std::vector<int>>& v);

#endif //RADIX_SORT_H
