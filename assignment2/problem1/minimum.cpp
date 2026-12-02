/**
 *
 * minimum.cpp
 *
 * SWE2016 Algorithms
 * Homework 2 - Problem 1
 *
 * Minimum value
 * - input: input.txt
 * - output: output.txt
 *
 * ------------------------------
 * NOTE: (ENVIRONMENT)
 * ------------------------------
 * THIS CODE SHOULD BE COMPILED IN C++17 ENVIRONMENT
 * (-std=c++17)
 * ------------------------------
 *
 */

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <numeric>
#include <vector>

#ifdef __cpp_lib_parallel_algorithm
#include <execution>
#define USE_PARALLEL 1
#else
#define USE_PARALLEL 0
#endif

using namespace std;

struct Interval {
    long long left;
    long long right;
    enum Type {
        LESS,
        GREATER
    } type;

    bool operator<(const Interval &other) const {
        if (left != other.left)
            return left < other.left;
        return right < other.right;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // Read input data
    ifstream fin{"input.txt"};
    int n;
    fin >> n;

    vector<long long> P(n), Q(n);
    for (auto &p : P)
        fin >> p;
    for (auto &q : Q)
        fin >> q;
    fin.close();

    // Calculate the intervals where P[i] < Q[i] and P[i] > Q[i]
    vector<Interval> intervals;
    intervals.reserve(n);
    for (int i = 0; i < n; i++) {
        if (P[i] < Q[i]) {
            intervals.push_back({P[i], Q[i], Interval::LESS});
        }
        else if (P[i] > Q[i]) {
            intervals.push_back({Q[i], P[i], Interval::GREATER});
        }
        // If P[i] == Q[i], we can simply ignore it.
    }
    sort(begin(intervals), end(intervals));

    // max right value in less group
    long long max_right_less{-1LL};
    // max right value in greater group
    long long max_right_greater{-1LL};
    // max overlap between intervals
    long long max_overlap{0LL};

    for (const auto &interval : intervals) {
        if (interval.type == Interval::LESS) { // P[i] < Q[i]
            // If overlap exits
            if (max_right_greater > interval.left) {
                // Update the overlap
                auto overlap = min(interval.right, max_right_greater) - interval.left;
                max_overlap = max(max_overlap, overlap);
            }
            max_right_less = max(max_right_less, interval.right);
        }
        else { // P[i] > Q[i]
            // If overlap exits
            if (max_right_less > interval.left) {
                auto overlap = min(interval.right, max_right_less) - interval.left;
                max_overlap = max(max_overlap, overlap);
            }
            max_right_greater = max(max_right_greater, interval.right);
        }
    }

    long long mae = transform_reduce(
#if USE_PARALLEL
        execution::par_unseq,
#endif
        begin(P), end(P), begin(Q),
        0LL, plus<>(), // Accumulate sum of...
        [](long long p, long long q) { // |P_i - Q_i|
            return abs(p - q);
        });

    ofstream fout{"output.txt"};
    fout << mae - 2 * max_overlap << endl;
    fout.close();

    return 0;
}