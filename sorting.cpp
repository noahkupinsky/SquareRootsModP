//
// Created by Noah Kupinsky on 7/17/25.
//

#include <tbb/parallel_sort.h>
#include "sorting.h"
#include <future>
#include <thread>

using std::vector;

bool lex_compare(const vector<int>& a, const vector<int>& b) {
    return a < b;
}

void tbb_parallel_sort(vector<vector<int>>& v) {
    tbb::parallel_sort(v.begin(), v.end(), lex_compare);
}

void radix_sort(const int p, vector<vector<int>>& list) {
    const int digits = static_cast<int>(list[0].size());

    for (int digit = digits - 1; digit >= 0; --digit) {
        // p buckets for values in [0, p)
        vector<vector<vector<int>>> buckets(p);

        // Bucket fill can be parallelized
        const size_t N = list.size();
        const size_t num_threads = std::thread::hardware_concurrency();
        const size_t block_size = (N + num_threads - 1) / num_threads;

        std::vector<std::future<vector<vector<vector<int>>>>> futures;

        for (size_t t = 0; t < num_threads; ++t) {
            size_t start = t * block_size;
            size_t end = std::min(start + block_size, N);

            futures.push_back(std::async(std::launch::async, [start, end, digit, p, &list]() {
                vector<vector<vector<int>>> local_buckets(p);
                for (size_t i = start; i < end; ++i) {
                    const int key = list[i][digit];
                    local_buckets[key].push_back(std::move(list[i]));
                }
                return local_buckets;
            }));
        }

        // Merge buckets from all threads
        vector<vector<vector<int>>> merged_buckets(p);
        for (auto& fut : futures) {
            auto local_buckets = fut.get();
            for (int i = 0; i < p; ++i) {
                auto& target_bucket = merged_buckets[i];
                auto& source_bucket = local_buckets[i];
                target_bucket.insert(target_bucket.end(),
                                     std::make_move_iterator(source_bucket.begin()),
                                     std::make_move_iterator(source_bucket.end()));
            }
        }

        // Reassemble list from buckets (preserves stability)
        size_t idx = 0;
        for (int i = 0; i < p; ++i) {
            for (auto& vec : merged_buckets[i]) {
                list[idx++] = std::move(vec);
            }
        }
    }
}
