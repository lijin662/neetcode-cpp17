#pragma once
#include <functional>
#include <optional>
#include <queue>
#include <vector>
// 堆与优先队列。Top K 用小根堆保留最大 k 个，O(n log(k+1))。流式中位数插入 O(log n)、查询
// O(1)。
namespace nc {
using namespace std;
inline vector<int> topK(const vector<int> &a, int k) {
    if (k <= 0)
        return {};
    priority_queue<int, vector<int>, greater<int>> q;
    for (int x : a) {
        q.push(x);
        if (int(q.size()) > k)
            q.pop();
    }
    vector<int> ans;
    while (!q.empty()) {
        ans.push_back(q.top());
        q.pop();
    }
    return ans; // 升序
}
struct Median {
    priority_queue<int> lo;
    priority_queue<int, vector<int>, greater<int>> hi;
    void add(int x) {
        lo.push(x);
        hi.push(lo.top());
        lo.pop();
        if (lo.size() < hi.size()) {
            lo.push(hi.top());
            hi.pop();
        }
    }
    optional<double> get() const {
        if (lo.empty())
            return nullopt;
        if (lo.size() == hi.size())
            return (double(lo.top()) + hi.top()) / 2;
        return lo.top();
    }
};
} // namespace nc
