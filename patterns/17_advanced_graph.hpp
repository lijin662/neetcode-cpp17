#pragma once
#include "16_range.hpp"
#include <algorithm>
#include <array>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <utility>
#include <vector>
// 拓扑排序、最短路与最小生成树。拓扑 O(V+E)，堆优化 Dijkstra 与 Prim 为 O(V+E
// log(E+1))，Kruskal 为 O(V+E log(E+1))。
namespace nc {
using namespace std;
// u -> v 表示 u 必须先于 v，有环返回 nullopt
inline optional<vector<int>> topo(const vector<vector<int>> &g) {
    vector<int> deg(g.size()), ans;
    queue<int> q;
    for (auto &edges : g)
        for (int v : edges)
            ++deg[v];
    for (int i = 0; i < int(g.size()); ++i)
        if (!deg[i])
            q.push(i);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        ans.push_back(u);
        for (int v : g[u])
            if (!--deg[v])
                q.push(v);
    }
    if (ans.size() != g.size())
        return nullopt;
    return ans;
}
using Weighted = vector<vector<pair<int, int>>>; // g[u] 存 (v,w)
inline constexpr long long INF = numeric_limits<long long>::max() / 4;
// 非负边，真实距离须小于 INF。不可达保留 INF。
inline vector<long long> dijkstra(const Weighted &g, int src) {
    using P = pair<long long, int>;
    priority_queue<P, vector<P>, greater<P>> q;
    vector<long long> d(g.size(), INF);
    d[src] = 0;
    q.emplace(0, src);
    while (!q.empty()) {
        auto [du, u] = q.top();
        q.pop();
        if (d[u] != du)
            continue;
        for (auto [v, w] : g[u])
            if (du + w < d[v]) {
                d[v] = du + w;
                q.emplace(d[v], v);
            }
    }
    return d;
}
// 无向图要存双向边，断开时没有生成树
inline optional<long long> prim(const Weighted &g) {
    if (g.empty())
        return 0;
    using P = pair<int, int>;
    priority_queue<P, vector<P>, greater<P>> q;
    vector<int> used(g.size());
    size_t count = 0;
    long long ans = 0;
    q.emplace(0, 0);
    while (!q.empty()) {
        auto [cost, u] = q.top();
        q.pop();
        if (used[u])
            continue;
        used[u] = 1;
        ++count;
        ans += cost;
        for (auto [v, w] : g[u])
            if (!used[v])
                q.emplace(w, v);
    }
    if (count != g.size())
        return nullopt;
    return ans;
}
// 依赖 16_range.hpp 中的 DSU，边为 {权重,u,v}
inline optional<long long> kruskal(int n, vector<array<int, 3>> edges) {
    sort(edges.begin(), edges.end());
    DSU d(n);
    long long cost = 0;
    for (auto [w, u, v] : edges)
        if (d.join(u, v)) {
            cost += w;
            --n;
        }
    if (n > 1)
        return nullopt;
    return cost;
}
} // namespace nc
