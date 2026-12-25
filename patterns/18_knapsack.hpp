#pragma once
#include <algorithm>
#include <cassert>
#include <limits>
#include <utility>
#include <vector>
// 背包、区间 DP 与状态机。背包 O(nC)，区间 DP O(n³) 时间 O(n²) 空间，状态机 O(n)。
namespace nc {
using namespace std;
// 物品为 (正重量,价值)，容量至多 cap。恰好装满需改初始化。
inline long long knapsack(const vector<pair<int, int>> &items, int cap,
                          bool reuse = false) {
    vector<long long> dp(cap + 1);
    for (auto [w, v] : items) {
        assert(w > 0);
        if (reuse) {
            for (int j = w; j <= cap; ++j)
                dp[j] = max(dp[j], dp[j - w] + v);
        } else {
            for (int j = cap; j >= w; --j)
                dp[j] = max(dp[j], dp[j - w] + v);
        }
    }
    return dp[cap];
}
// 相邻合并最小代价，修改最后的区间代价即可迁移
inline long long mergeCost(const vector<int> &a) {
    int n = a.size();
    vector<long long> p(n + 1);
    for (int i = 0; i < n; ++i)
        p[i + 1] = p[i] + a[i];
    vector<vector<long long>> dp(n + 1, vector<long long>(n + 1));
    for (int len = 2; len <= n; ++len)
        for (int l = 0; l + len <= n; ++l) {
            int r = l + len;
            dp[l][r] = numeric_limits<long long>::max();
            for (int k = l + 1; k < r; ++k)
                dp[l][r] = min(dp[l][r], dp[l][k] + dp[k][r] + p[r] - p[l]);
        }
    return dp[0][n];
}
// 可重复交易，卖出扣费。用昨天的状态更新今天。
inline long long profit(const vector<int> &prices, int fee = 0) {
    long long cash = 0, hold = numeric_limits<long long>::lowest() / 2;
    for (int p : prices) {
        auto prev = cash;
        cash = max(cash, hold + p - fee);
        hold = max(hold, prev - p);
    }
    return cash;
}
} // namespace nc
