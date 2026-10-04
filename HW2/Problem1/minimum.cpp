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

// sequence P, Q: each contains n numbers
// Pick two position in sequence Q and exchange them.
// but at most one time (0 or 1 time)
// make \Sum_{i=1}^{n} |P_i - Q_i| as small as possible.

// input is read from "input.txt", like:
// line 1: n (1 <= n <= 200,000)
// line 2: n space-separated integers P_1 to P_n
// line 3: n space-separated integers Q_1 to Q_n
// NOTE -> (1 <= P_i, Q_i <= 10^9)

#include <algorithm>
#include <execution>
#include <fstream>
#include <iostream>
#include <numeric>
#include <vector>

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

    // Step 1. Read input from input.txt
    ifstream fin("input.txt");
    int n; // number of elements in sequence P, Q
    fin >> n;

    /// @todo long long or int?
    vector<long long> P(n), Q(n);
    for (auto &p : P)
        fin >> p;
    for (auto &q : Q)
        fin >> q;
    fin.close();

    vector<Interval> intervals;
    intervals.reserve(n);
    for (int i = 0; i < n; i++) {
        if (P[i] < Q[i]) {
            intervals.push_back({P[i], Q[i], Interval::LESS});
        }
        else if (P[i] > Q[i]) {
            intervals.push_back({Q[i], P[i], Interval::GREATER});
        }
    }
    sort(begin(intervals), end(intervals));

    long long max_right_less = -1LL;
    long long max_right_greater = -1LL;
    long long max_overlap = 0LL;

    for (const auto &interval : intervals) {
        if (interval.type == Interval::LESS) {
            if (max_right_greater > interval.left) {
                auto overlap = min(interval.right, max_right_greater) - interval.left;
                max_overlap = max(max_overlap, overlap);
            }
            max_right_less = max(max_right_less, interval.right);
        }
        else if (interval.type == Interval::GREATER) {
            if (max_right_less > interval.left) {
                auto overlap = min(interval.right, max_right_less) - interval.left;
                max_overlap = max(max_overlap, overlap);
            }
            max_right_greater = max(max_right_greater, interval.right);
        }
    }

    auto mae = transform_reduce(
        execution::par_unseq,
        begin(P), end(P), begin(Q),
        0ULL, plus<>(), // Accumulate sum of...
        [](auto p, auto q) { // |P_i - Q_i|
            return abs(p - q);
        });
    long long min_sum = mae - 2 * max_overlap;

    // Step 2. Write output to output.txt
    ofstream fout("output.txt");
    fout << min_sum << endl;
    fout.close();

    return 0;
}