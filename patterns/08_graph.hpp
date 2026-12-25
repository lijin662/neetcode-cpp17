#pragma once
#include <queue>
#include <utility>
#include <vector>
// 邻接表、DFS 与 BFS。遍历 O(V+E)，网格 O(行×列)。等权边最短路用 BFS，入队即标记。
namespace nc {
using namespace std;
using Graph = vector<vector<int>>;
inline Graph build(int n, const vector<pair<int, int>> &edges, bool directed = false) {
    Graph g(n);
    for (auto [u, v] : edges) {
        g[u].push_back(v);
        if (!directed)
            g[v].push_back(u);
    }
    return g;
}
inline void dfs(const Graph &g, int u, vector<int> &seen) {
    if (seen[u])
        return;
    seen[u] = 1;
    for (int v : g[u])
        dfs(g, v, seen);
}
inline vector<int> bfs(const Graph &g, const vector<int> &sources) {
    vector<int> d(g.size(), -1);
    queue<int> q;
    for (int s : sources)
        if (d[s] < 0) {
            d[s] = 0;
            q.push(s);
        }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : g[u])
            if (d[v] < 0) {
                d[v] = d[u] + 1;
                q.push(v);
            }
    }
    return d;
}
// 矩形网格，0 可走，1 为墙。需要八方向时改 dirs。
inline vector<vector<int>> gridBfs(const vector<vector<int>> &a, int x, int y) {
    int m = a.size(), n = m ? a[0].size() : 0;
    vector<vector<int>> d(m, vector<int>(n, -1));
    auto valid = [&](int i, int j) {
        return i >= 0 && i < m && j >= 0 && j < n && !a[i][j] && d[i][j] < 0;
    };
    if (!valid(x, y))
        return d;
    queue<pair<int, int>> q;
    q.emplace(x, y);
    d[x][y] = 0;
    int dirs[][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    while (!q.empty()) {
        auto [i, j] = q.front();
        q.pop();
        for (auto [di, dj] : dirs) {
            int u = i + di, v = j + dj;
            if (valid(u, v)) {
                d[u][v] = d[i][j] + 1;
                q.emplace(u, v);
            }
        }
    }
    return d;
}
} // namespace nc
