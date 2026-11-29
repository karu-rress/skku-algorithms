/**
 *
 * mst.cpp
 *
 * SWE2016 Algorithms
 * Homework 5 - Problem 1
 *
 * MSTs in a Graph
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
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct Edge {
    int u, v, id;
    long long w;
};

class DSU {
public:
    explicit DSU(int n)
        : parent(n)
        , size(n, 1) {
        for (int i{}; i < n; ++i)
            parent[i] = i;
    }

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b)
            return;
        if (size[a] < size[b])
            swap(a, b);
        parent[b] = a;
        size[a] += size[b];
    }

private:
    vector<int> parent;
    vector<int> size;
};

int main() {
    ifstream fin{"input.txt"};

    int n, m;
    fin >> n >> m;

    vector<Edge> edges(m);
    vector<pair<int, int>> originalEndpoints(m);

    for (int i{}; i < m; ++i) {
        int u, v;
        long long w;
        fin >> u >> v >> w;
        originalEndpoints[i] = {u, v};
        edges[i] = {u - 1, v - 1, i, w};
    }

    sort(begin(edges), end(edges), [](const Edge &a, const Edge &b) {
        return a.w < b.w;
    });

    vector<string> answer(m);
    DSU dsu(n);

    vector<vector<pair<int, int>>> adj(n);
    vector<char> touched(n, false);
    vector<int> touchedVertices;

    vector<int> tin(n, -1), low(n, -1);
    vector<int> parentVertex(n, -1), parentEdge(n, -1);
    vector<size_t> nextEdge(n, 0);
    vector<char> isBridge(m, false);
    vector<int> stack;
    stack.reserve(n);

    for (int l{}; l < m;) {
        int r{l + 1};
        while (r < m && edges[r].w == edges[l].w)
            ++r;

        touchedVertices.clear();

        auto touch = [&](int v) {
            if (!touched[v]) {
                touched[v] = true;
                touchedVertices.push_back(v);
                tin[v] = -1;
                low[v] = -1;
                parentVertex[v] = -1;
                parentEdge[v] = -1;
                nextEdge[v] = 0;
            }
        };

        for (int i{l}; i < r; ++i) {
            int ru{dsu.find(edges[i].u)};
            int rv{dsu.find(edges[i].v)};
            if (ru == rv) {
                answer[edges[i].id] = "none";
                continue;
            }

            touch(ru);
            touch(rv);
            adj[ru].push_back({rv, edges[i].id});
            adj[rv].push_back({ru, edges[i].id});
        }

        int timer{};
        stack.clear();

        for (int root : touchedVertices) {
            if (tin[root] != -1)
                continue;

            tin[root] = low[root] = timer++;
            stack.push_back(root);

            while (!stack.empty()) {
                int v{stack.back()};

                if (nextEdge[v] < adj[v].size()) {
                    auto [to, edgeId] = adj[v][nextEdge[v]++];

                    if (edgeId == parentEdge[v])
                        continue;

                    if (tin[to] == -1) {
                        parentVertex[to] = v;
                        parentEdge[to] = edgeId;
                        tin[to] = low[to] = timer++;
                        stack.push_back(to);
                    }
                    else {
                        low[v] = min(low[v], tin[to]);
                    }
                }
                else {
                    stack.pop_back();

                    if (parentVertex[v] != -1) {
                        int p{parentVertex[v]};
                        if (low[v] > tin[p])
                            isBridge[parentEdge[v]] = true;

                        low[p] = min(low[p], low[v]);
                    }
                }
            }
        }

        for (int i{l}; i < r; ++i) {
            int id{edges[i].id};
            if (answer[id].empty())
                answer[id] = isBridge[id] ? "all" : "at least one";
        }

        for (int i{l}; i < r; ++i) {
            dsu.unite(edges[i].u, edges[i].v);
        }

        for (int v : touchedVertices) {
            adj[v].clear();
            touched[v] = false;
        }

        l = r;
    }

    ofstream fout{"output.txt"};
    for (int i{}; i < m; ++i) {
        fout << originalEndpoints[i].first << ' '
             << originalEndpoints[i].second << ' '
             << answer[i] << '\n';
    }

    return 0;
}
