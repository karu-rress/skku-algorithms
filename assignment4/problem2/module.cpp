/**
 *
 * module.cpp
 *
 * SWE2016 Algorithms
 * Homework 4 - Problem 2
 *
 * Module Deployment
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

#include <fstream>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream fin{"input.txt"};

    int n, m;
    fin >> n >> m;

    // Store incoming edges / u -> v.
    vector<vector<int>> predecessors(n + 1);

    // Count the outgoing edges of each module.
    vector<int> outdegree(n + 1, 0);

    for (int i{}; i < m; ++i) {
        int u, v;
        fin >> u >> v;

        predecessors[v].push_back(u);
        ++outdegree[u];
    }

    priority_queue<int> pq;
    for (int i{1}; i <= n; ++i) {
        if (outdegree[i] == 0)
            pq.push(i);
    }

    vector<int> rank(n + 1);

    int currentRank{n}; // rank in reverse order
    while (!pq.empty()) {
        int v{pq.top()};
        pq.pop();

        rank[v] = currentRank--;

        for (int u : predecessors[v]) {
            --outdegree[u];

            if (outdegree[u] == 0)
                pq.push(u);
        }
    }

    ofstream fout{"output.txt"};
    for (int i{1}; i <= n; ++i) {
        if (i > 1)
            fout << ' ';

        fout << rank[i];
    }

    fout << '\n';

    return 0;
}
