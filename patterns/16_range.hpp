#pragma once
#include <numeric>
#include <utility>
#include <vector>
// 并查集与线段树。并查集操作均摊 O(α(n))。线段树单点赋值、区间求和 O(log n)，建空树
// O(n)。
namespace nc {
using namespace std;
struct DSU {
    vector<int> p, sz;
    explicit DSU(int n) : p(n), sz(n, 1) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool join(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y)
            return false;
        if (sz[x] < sz[y])
            swap(x, y);
        p[y] = x;
        sz[x] += sz[y];
        return true;
    }
};
struct SegTree {
    int n;
    vector<long long> t;
    explicit SegTree(int size) : n(size), t(2 * size) {}
    void assign(int i, long long x) {
        i += n;
        t[i] = x;
        while (i > 1) {
            i /= 2;
            t[i] = t[2 * i] + t[2 * i + 1];
        }
    }
    // [l,r)，切换为最大值时同时修改合并和单位元
    long long sum(int l, int r) const {
        long long ans = 0;
        for (l += n, r += n; l < r; l /= 2, r /= 2) {
            if (l & 1)
                ans += t[l++];
            if (r & 1)
                ans += t[--r];
        }
        return ans;
    }
};
} // namespace nc
