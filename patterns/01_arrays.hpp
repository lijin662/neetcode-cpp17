#pragma once
#include <array>
#include <optional>
#include <stack>
#include <vector>
// 数组、栈与队列。固定容量插入 O(n)，动态数组尾插均摊 O(1)，栈和队列取出前检查非空。
namespace nc {
using namespace std;
// 有效元素在 [0,n)，从右向左移动防止覆盖
template <size_t N> bool insertAt(array<int, N> &a, int &n, int i, int x) {
    if (i < 0 || i > n || n >= int(N))
        return false;
    for (int j = n; j > i; --j)
        a[j] = a[j - 1];
    a[i] = x;
    ++n;
    return true;
}
// 有序数组原地去重，返回有效长度。修改保留条件可用于过滤。
inline int compact(vector<int> &a) {
    int w = 0;
    for (int x : a)
        if (!w || a[w - 1] != x)
            a[w++] = x;
    return w;
}
// 两个栈模拟 FIFO。每个元素最多搬一次，均摊 O(1)。
struct TwoStackQueue {
    stack<int> in, out;
    void push(int x) { in.push(x); }
    optional<int> pop() {
        if (out.empty())
            while (!in.empty()) {
                out.push(in.top());
                in.pop();
            }
        if (out.empty())
            return nullopt;
        int x = out.top();
        out.pop();
        return x;
    }
};
} // namespace nc
