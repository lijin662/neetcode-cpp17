#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>
// 数学与几何。快速幂 O(log e)，方向判断 O(1)，矩阵旋转 O(n²)。
namespace nc {
using namespace std;
// e>=0，mod 为正 int，乘法使用 64 位
inline long long modPow(long long x, long long e, int mod) {
    assert(e >= 0 && mod > 0);
    x = (x % mod + mod) % mod;
    long long ans = 1 % mod;
    while (e) {
        if (e & 1)
            ans = ans * x % mod;
        x = x * x % mod;
        e >>= 1;
    }
    return ans;
}
// 坐标绝对值不超过 1e9。正值左转，负值右转，零共线。
using Point = pair<long long, long long>;
inline long long cross(Point a, Point b, Point c) {
    return (b.first - a.first) * (c.second - a.second) -
           (b.second - a.second) * (c.first - a.first);
}
inline void rotate90(vector<vector<int>> &a) {
    int n = a.size();
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < i; ++j)
            swap(a[i][j], a[j][i]);
    for (auto &row : a)
        reverse(row.begin(), row.end()); // 方阵顺时针
}
} // namespace nc
