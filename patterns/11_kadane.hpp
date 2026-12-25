#pragma once
#include <algorithm>
#include <array>
#include <optional>
#include <vector>
// Kadane 最大连续子数组。O(n) 时间、O(1) 额外空间。要求非空，空输入返回
// nullopt。全负数不能默认答案为 0。
namespace nc {
using namespace std;
struct Segment {
    long long sum;
    int l, r;
}; // [l,r)，并列保留最早结束的区间
inline optional<Segment> kadane(const vector<int> &a) {
    if (a.empty())
        return nullopt;
    long long cur = a[0];
    int start = 0;
    Segment best{cur, 0, 1};
    for (int i = 1; i < int(a.size()); ++i) {
        // cur 是必须以 i-1 结尾的最优和。负前缀只会拖累下一段。
        if (cur < 0) {
            cur = a[i];
            start = i;
        } else
            cur += a[i];
        if (cur > best.sum)
            best = {cur, start, i + 1};
    }
    return best;
}
inline optional<long long> maxSubarray(const vector<int> &a) {
    auto ans = kadane(a);
    if (!ans)
        return nullopt;
    return ans->sum;
}
// 跨尾首的最大和 = 总和 - 中间最小段。全负时不能删掉整个数组。
inline optional<long long> circularMax(const vector<int> &a) {
    auto best = maxSubarray(a);
    if (!best || *best < 0)
        return best;
    long long total = 0, cur = 0, mn = a[0];
    for (int x : a) {
        total += x;
        cur = min(0LL, cur) + x;
        mn = min(mn, cur);
    }
    return max(*best, total - mn);
}
} // namespace nc
