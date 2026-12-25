#pragma once
#include <algorithm>
#include <string_view>
#include <vector>
// 一维与二维动态规划。最长严格递增子序列 O(n log n)，最长公共子序列 O(mn) 时间、O(n)
// 空间。
namespace nc {
using namespace std;
inline int lis(const vector<int> &a) {
    vector<int> tails;
    for (int x : a) {
        // tails[i] 表示长度 i+1 的最小末尾值。非递减改 upper_bound。
        auto it = lower_bound(tails.begin(), tails.end(), x);
        if (it == tails.end())
            tails.push_back(x);
        else
            *it = x;
    }
    return tails.size();
}
inline int lcs(string_view a, string_view b) {
    vector<int> dp(b.size() + 1);
    for (char x : a) {
        int diag = 0;
        for (size_t j = 1; j <= b.size(); ++j) {
            int up = dp[j];
            dp[j] = x == b[j - 1] ? diag + 1 : max(up, dp[j - 1]);
            diag = up;
        }
    }
    return dp.back();
}
} // namespace nc
