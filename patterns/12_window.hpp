#pragma once
#include <algorithm>
#include <cassert>
#include <numeric>
#include <optional>
#include <string_view>
#include <utility>
#include <vector>
// 双指针与滑动窗口。以下扫描均为 O(n)。最长窗口在非法时收缩，最短窗口在满足时收缩。
namespace nc {
using namespace std;
// 有序数组对撞，返回两个不同下标
inline optional<pair<int, int>> pairSum(const vector<int> &a, long long target) {
    int l = 0, r = int(a.size()) - 1;
    while (l < r) {
        long long s = 0LL + a[l] + a[r];
        if (s == target)
            return make_pair(l, r);
        if (s < target)
            ++l;
        else
            --r;
    }
    return nullopt;
}
inline optional<long long> fixedMax(const vector<int> &a, int k) {
    if (k <= 0 || k > int(a.size()))
        return nullopt;
    long long s = accumulate(a.begin(), a.begin() + k, 0LL), best = s;
    for (int i = k; i < int(a.size()); ++i) {
        s += 0LL + a[i] - a[i - k];
        best = max(best, s);
    }
    return best;
}
// 按字节统计。改变违规条件即可复用。
inline int longestUnique(string_view s) {
    int cnt[256] = {}, l = 0, best = 0;
    for (int r = 0; r < int(s.size()); ++r) {
        unsigned char c = s[r];
        ++cnt[c];
        while (cnt[c] > 1)
            --cnt[static_cast<unsigned char>(s[l++])];
        best = max(best, r - l + 1);
    }
    return best;
}
// 元素非负，target>0，无解返回 0。含负数不能直接套。
inline int shortestAtLeast(const vector<int> &a, long long target) {
    assert(target > 0);
    long long sum = 0;
    int l = 0, best = 0;
    for (int r = 0; r < int(a.size()); ++r) {
        sum += a[r];
        while (sum >= target) {
            if (!best || r - l + 1 < best)
                best = r - l + 1;
            sum -= a[l++];
        }
    }
    return best;
}
} // namespace nc
