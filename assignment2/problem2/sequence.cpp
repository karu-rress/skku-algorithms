/**
 *
 * sequence.cpp
 *
 * SWE2016 Algorithms
 * Homework 2 - Problem 2
 *
 * Valid Sequence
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
#include <vector>

using namespace std;

// Check if the sequence is valid
// v: array, n: size, k: max distance
bool is_valid(const vector<long long> &v, int n, int k) {
    // nearest smaller element to the right
    vector<int> r(n + 1, n + 1);

    // monotonic stack
    vector<int> st;
    st.reserve(n);

    for (int i = 1; i <= n; ++i) {
        // Check if smaller element
        while (!st.empty() && v[st.back()] > v[i]) {
            r[st.back()] = i;
            st.pop_back();
        }
        st.push_back(i);
    }

    for (int i = 1; i <= n; ++i) {
        // All elems must have smaller elem within k
        if (r[i] - i > k)
            return false;
    }
    return true;
}

int main() {
    ios_base::sync_with_stdio(false);

    ifstream fin{"input.txt"};
    int n, k;
    fin >> n >> k;

    // in this problem, using 1-based indexing
    vector<long long> A(n + 1);
    for (int i = 1; i <= n; ++i) {
        fin >> A[i];
    }
    fin.close();

    // r contains the index of nearest smaller elem
    vector<int> r(n + 1, n + 1);
    vector<int> st;
    st.reserve(n);

    for (int i = 1; i <= n; ++i) {
        // Check if smaller element
        while (!st.empty() && A[st.back()] > A[i]) {
            r[st.back()] = i;
            st.pop_back();
        }
        st.push_back(i);
    }

    // Violating indices: not exists in k distance
    vector<int> violating;
    for (int i{1}; i <= n; ++i) {
        if (r[i] - i > k)
            violating.push_back(i);
    }

    if (violating.empty()) {
        ofstream fout{"output.txt"};
        fout << "YES" << endl;
        return 0;
    }

    // check for swap
    int v{violating[0]};
    vector<pair<int, int>> candidates;

    // candidate 1. swap A[v] with left larger elem
    int best_x_before_v{-1};
    long long max_val_before_v{-1LL};
    for (int i = 1; i < v; ++i) {
        if (A[i] > A[v] && A[i] > max_val_before_v) {
            max_val_before_v = A[i];
            best_x_before_v = i;
        }
    }
    if (best_x_before_v != -1) {
        candidates.push_back({best_x_before_v, v});
    }

    // candidate 2. get small elem into [v+1, v+k]
    int limit{min(n, v + k)};
    if (v + 1 <= n) {
        int y_min{v + 1};
        for (int j{v + 1}; j <= n; ++j) {
            if (A[j] < A[v])
                y_min = j;
        }

        if (A[y_min] < A[v]) {
            int max_x{v + 1};
            for (int x{v + 1}; x <= limit; ++x) {
                if (A[x] > A[max_x])
                    max_x = x;
            }
            candidates.push_back({max_x, y_min});
            candidates.push_back({v + 1, y_min});
            candidates.push_back({limit, y_min});

            for (int viol : violating) {
                if (viol >= v + 1 && viol <= limit)
                    candidates.push_back({viol, y_min});
            }
        }
    }

    // candidate 3. swap r[x] with x in the interval
    for (int x = v + 1; x <= limit; ++x) {
        if (r[x] <= n && A[r[x]] < A[v])
            candidates.push_back({x, r[x]});
    }

    // Now check if any of candidates make it valid
    bool possible{false};
    for (const auto &[x, y] : candidates) {
        if (x >= 1 && x < y && y <= n && A[y] < A[x]) {
            swap(A[x], A[y]);
            if (is_valid(A, n, k)) {
                possible = true;
                break;
            }
            swap(A[x], A[y]); // revert for next candidate
        }
    }

    ofstream fout{"output.txt"};
    fout << (possible ? "YES" : "NO") << endl;
    return 0;
}
