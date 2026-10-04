/**
 *
 * sample.cpp
 *
 * SWE2016 Algorithms
 * Homework 1 - Problem 2
 *
 * Sample Reassignment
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
#include <fstream>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

struct Interval {
    long long left; // starting point
    long long right; // end point
};

int main() {
    int n; // number of incubators

    // Step 1. Read input from input.txt
    ifstream fin("input.txt");
    fin >> n;

    // this vector of pair stores each incubator's information
    // .first: p_i, .second: q_i
    vector<pair<long long, long long>> v(n);

    for (int i = 0; i < n; i++)
        fin >> v[i].first; // p_i
    for (int i = 0; i < n; i++)
        fin >> v[i].second; // q_i
    fin.close();

    long long initial_sum = 0LL;
    for (const auto &pq : v) {
        initial_sum += abs(pq.first - pq.second);
    }

    // Step 2. split the vector whether p_i < q_i or p_i > q_i
    // as we've used pair for another use, using struct here
    vector<Interval> a; // p_i is smaller
    vector<Interval> b; // p_i is larger

    a.reserve(n);
    b.reserve(n); // to improve allocation overhead, reserve memory

    for (const auto &[p, q] : v) {
        if (p < q)
            a.push_back({ p, q });

        else if (p > q)
            // reversed here so left has smaller value
            b.push_back({ q, p });

        // if p_i == q_i, do nothing as already matched
    }

    // Step 3. sort the vectors by p_i
    auto cmp_intvl = [](const Interval &elem1, const Interval &elem2) {
        return elem1.left < elem2.left;
    };
    // safe to sort() for empty vectors, as it does nothing
    sort(begin(a), end(a), cmp_intvl); // p < q, sorted by p(left)
    sort(begin(b), end(b), cmp_intvl); // p > q, sorted by q(left)

    long long max_overlap = 0LL;

    // Step 4. Find the max overlap interval
    size_t idx_a = 0;
    size_t idx_b = 0;
    long long max_right_a = -1LL;
    long long max_right_b = -1LL;

    for (const auto &elem_b : b) {
        while (idx_a < a.size() && a[idx_a].left <= elem_b.left) {
            max_right_a = max(max_right_a, a[idx_a].right);
            idx_a++;
        }
        if (max_right_a > elem_b.left) {
            long long overlap = min(max_right_a, elem_b.right) - elem_b.left;
            max_overlap = max(max_overlap, overlap); // update max value
        }
    }

    for (const auto &elem_a : a) {
        while (idx_b < b.size() && b[idx_b].left <= elem_a.left) {
            max_right_b = max(max_right_b, b[idx_b].right);
            idx_b++;
        }
        if (max_right_b > elem_a.left) {
            long long overlap = min(max_right_b, elem_a.right) - elem_a.left;
            max_overlap = max(max_overlap, overlap); // update max value
        }
    }

    long long min_total_cost = initial_sum - 2 * max_overlap;

    ofstream fout("output.txt");
    fout << min_total_cost << endl;
    fout.close();

    return 0;
}