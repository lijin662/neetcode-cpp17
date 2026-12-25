#pragma once
#include <utility>
#include <vector>
// 二分搜索与答案二分。O(log 区间长度) 次判断。先确定单调性，找不到时返回右端哨兵。
namespace nc {
using namespace std;
// [l,r) 内 false ... true，r 不参与判断。要求 r-l 能放入 long long。
template <class F> long long firstTrue(long long l, long long r, F ok) {
    while (l < r) {
        auto m = l + (r - l) / 2;
        if (ok(m))
            r = m;
        else
            l = m + 1;
    }
    return l;
}
// 有序数组中等于 x 的范围 [lo,hi)，出现次数 hi-lo
inline pair<int, int> equalRange(const vector<int> &a, int x) {
    return {firstTrue(0, a.size(), [&](int i) { return a[i] >= x; }),
            firstTrue(0, a.size(), [&](int i) { return a[i] > x; })};
}
} // namespace nc
