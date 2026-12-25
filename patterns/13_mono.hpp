#pragma once
#include <deque>
#include <vector>
// 单调栈与单调队列。O(n)。存下标以计算距离或判断过期，每个下标最多进出各一次。
namespace nc {
using namespace std;
inline vector<int> nextGreater(const vector<int> &a) {
    vector<int> ans(a.size(), -1), st;
    for (int i = 0; i < int(a.size()); ++i) {
        // 求大于等于时将 < 改为 <=
        while (!st.empty() && a[st.back()] < a[i]) {
            ans[st.back()] = i;
            st.pop_back();
        }
        st.push_back(i);
    }
    return ans;
}
inline vector<int> windowMax(const vector<int> &a, int k) {
    if (k <= 0)
        return {};
    deque<int> q;
    vector<int> ans;
    for (int i = 0; i < int(a.size()); ++i) {
        while (!q.empty() && q.front() <= i - k)
            q.pop_front();
        while (!q.empty() && a[q.back()] <= a[i])
            q.pop_back();
        q.push_back(i);
        if (i >= k - 1)
            ans.push_back(a[q.front()]);
    }
    return ans;
}
} // namespace nc
