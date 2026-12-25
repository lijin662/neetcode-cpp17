#pragma once
#include <array>
#include <numeric>
#include <unordered_map>
#include <vector>
// 哈希与前缀和。频次统计、前缀和计数平均 O(n)。区间查询预处理 O(n)，每次 O(1)。
namespace nc {
using namespace std;
template <class T> unordered_map<T, int> frequency(const vector<T> &a) {
    unordered_map<T, int> cnt;
    for (auto &x : a)
        ++cnt[x];
    return cnt;
}
inline vector<long long> prefix(const vector<int> &a) {
    vector<long long> p(a.size() + 1);
    for (size_t i = 0; i < a.size(); ++i)
        p[i + 1] = p[i] + a[i];
    return p; // [l,r) 用 p[r]-p[l]
}
// 有负数时也成立。先查再加，避免 k=0 时算入空段。
inline long long countSum(const vector<int> &a, long long k) {
    unordered_map<long long, int> seen{{0, 1}};
    long long s = 0, ans = 0;
    for (int x : a) {
        s += x;
        ans += seen[s - k];
        ++seen[s];
    }
    return ans;
}
// 每条操作为 [l,r) 加 d
inline vector<long long> rangeAdds(int n, const vector<array<int, 3>> &ops) {
    vector<long long> a(n + 1);
    for (auto [l, r, d] : ops) {
        a[l] += d;
        a[r] -= d;
    }
    partial_sum(a.begin(), a.end(), a.begin());
    a.pop_back();
    return a;
}
} // namespace nc
