/**
 *
 * road.cpp
 *
 * SWE2016 Algorithms
 * Homework 5 - Problem 2
 *
 * Road Construction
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

int main() {
    ifstream fin{"input.txt"};

    int n, m;
    fin >> n >> m;

    vector<vector<pair<int, int>>> adj(n);
    for (int id{}; id < m; ++id) {
        int u, v;
        fin >> u >> v;
        --u;
        --v;
        adj[u].push_back({v, id});
        adj[v].push_back({u, id});
    }

    vector<int> tin(n, -1), low(n, 0);
    vector<int> parent(n, -1), parentEdge(n, -1);
    vector<size_t> nextEdge(n, 0);
    vector<bool> isBridge(m, false);
    int timer{};

    for (int root{}; root < n; ++root) {
        if (tin[root] != -1)
            continue;

        vector<int> st;
        st.push_back(root);
        tin[root] = low[root] = timer++;

        while (!st.empty()) {
            int v{st.back()};

            if (nextEdge[v] < adj[v].size()) {
                auto [to, edgeId] = adj[v][nextEdge[v]++];

                if (edgeId == parentEdge[v])
                    continue;

                if (tin[to] == -1) {
                    parent[to] = v;
                    parentEdge[to] = edgeId;
                    tin[to] = low[to] = timer++;
                    st.push_back(to);
                }
                else {
                    low[v] = min(low[v], tin[to]);
                }
            }
            else {
                st.pop_back();

                if (parent[v] != -1) {
                    int p = parent[v];
                    if (low[v] > tin[p]) {
                        isBridge[parentEdge[v]] = true;
                    }
                    low[p] = min(low[p], low[v]);
                }
            }
        }
    }

    vector<char> visited(n, false);
    int answer{};

    for (int start{}; start < n; ++start) {
        if (visited[start]) {
            continue;
        }

        int componentSize{};
        vector<int> st;
        st.push_back(start);
        visited[start] = true;

        while (!st.empty()) {
            int v{st.back()};
            st.pop_back();
            ++componentSize;

            for (auto [to, edgeId] : adj[v]) {
                if (isBridge[edgeId] || visited[to])
                    continue;

                visited[to] = true;
                st.push_back(to);
            }
        }

        answer = max(answer, componentSize);
    }

    ofstream fout{"output.txt"};
    fout << answer << '\n';
    return 0;
}
