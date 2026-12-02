/**
 *
 * balls.cpp
 *
 * SWE2016 Algorithms
 * Homework 4 - Problem 1
 *
 * Linear Ball Configuration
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
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <vector>

using namespace std;

constexpr int MOD = 1'000'000'007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream fin{"input.txt"};

    int n, k;
    fin >> n >> k;

    vector<int> a(n);
    for (int i{}; i < n; ++i) 
        fin >> a[i];
    
    int H{};
    while ((H + 1) * (H + 1) <= k) 
        ++H;

    const int W = k + 1;
    const int rows = 2 * H + 1;

    vector<int> prev(rows * W, 0);
    vector<int> cur(rows * W, 0);

    auto id = [=](int h, int cost) { return (h + H) * W + cost; };

    prev[id(0, 0)] = 1;

    for (int i{1}; i <= n; ++i) {
        fill(begin(cur), end(cur), 0);

        int bound = min({H, i, n - i});
        int prevBound = min({H, i - 1, n - i + 1});
        int delta = (a[i - 1] == 0 ? 1 : -1);

        for (int h = -bound; h <= bound; ++h) {
            int x{abs(h)};
            int lo{x * (x + 1) / 2};
            int hi{k - x * (x - 1) / 2};
            int oldH1{h};
            int oldH2{h + delta};

            for (int cost{lo}; cost <= hi; ++cost) {
                int oldCost{cost - x};
                int value{};

                if (int y{abs(oldH1)}; y <= prevBound) {
                    int oldLo{y * (y + 1) / 2};
                    int oldHi{k - y * (y - 1) / 2};

                    if (oldLo <= oldCost && oldCost <= oldHi)
                        value = prev[id(oldH1, oldCost)];
                }

                if (int y{abs(oldH2)}; y <= prevBound) {
                    int oldLo{y * (y + 1) / 2};
                    int oldHi{k - y * (y - 1) / 2};

                    if (oldLo <= oldCost && oldCost <= oldHi) {
                        value += prev[id(oldH2, oldCost)];

                        if (value >= MOD)
                            value -= MOD;
                    }
                }

                cur[id(h, cost)] = value;
            }
        }

        prev.swap(cur);
    }

    int answer{};
    for (int cost{k % 2}; cost <= k; cost += 2) {
        answer += prev[id(0, cost)];

        if (answer >= MOD)
            answer -= MOD;
    }

    ofstream fout{"output.txt"};
    fout << answer << '\n';

    return 0;
}
