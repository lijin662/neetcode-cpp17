#pragma once
#include <algorithm>
#include <limits>
#include <utility>
#include <vector>
// 区间与贪心。排序 O(n log n)。合并按起点排序，最多不相交区间按终点排序。
namespace nc {
using namespace std;
using Interval = pair<int, int>; // 非空 [l,r)
inline vector<Interval> mergeIntervals(vector<Interval> a) {
    sort(a.begin(), a.end());
    vector<Interval> ans;
    for (auto [l, r] : a) {
        if (ans.empty() || l >= ans.back().second)
            ans.emplace_back(l, r);
        else
            ans.back().second = max(ans.back().second, r);
    }
    return ans;
}
// 选择最早结束的活动，给后续活动留足空间。只适合等权计数。
inline int maxDisjoint(vector<Interval> a) {
    sort(a.begin(), a.end(), [](auto x, auto y) { return x.second < y.second; });
    int end = numeric_limits<int>::min(), ans = 0;
    for (auto [l, r] : a)
        if (l >= end) {
            ++ans;
            end = r;
        }
    return ans;
}
} // namespace nc
