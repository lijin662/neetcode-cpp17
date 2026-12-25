#include "patterns/01_arrays.hpp"
#include "patterns/02_list.hpp"
#include "patterns/03_sort.hpp"
#include "patterns/04_binary.hpp"
#include "patterns/05_tree.hpp"
#include "patterns/06_heap.hpp"
#include "patterns/07_hash.hpp"
#include "patterns/08_graph.hpp"
#include "patterns/09_dp.hpp"
#include "patterns/10_bits.hpp"
#include "patterns/11_kadane.hpp"
#include "patterns/12_window.hpp"
#include "patterns/13_mono.hpp"
#include "patterns/14_backtrack.hpp"
#include "patterns/15_trie.hpp"
#include "patterns/16_range.hpp"
#include "patterns/17_advanced_graph.hpp"
#include "patterns/18_knapsack.hpp"
#include "patterns/19_interval.hpp"
#include "patterns/20_math.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>
using namespace nc;
int main() {
    // 数组、栈与队列
    {
        array<int, 4> a{1, 3};
        int n = 2;
        assert(insertAt(a, n, 1, 2) && a[2] == 3);
        vector<int> v{1, 1, 2};
        assert(compact(v) == 2);
        TwoStackQueue q;
        q.push(3);
        q.push(4);
        assert(q.pop() == 3);
    }
    // 链表与快慢指针
    {
        ListNode b{2}, a{1};
        assert(mergeLists(&a, &b) == &a);
        assert(middle(&a) == &b);
        assert(reverseList(&a) == &b);
        a.next = &b;
        assert(cycleEntry(&b) == &b);
    }
    // 递归与排序
    {
        for (int i = 0; i < 4; ++i) {
            vector<int> a{3, 2, 1, 2, 0};
            if (!i)
                insertionSort(a);
            if (i == 1)
                mergeSort(a);
            if (i == 2)
                quickSort(a, 0, a.size());
            if (i == 3)
                bucketSort(a, 4);
            assert(is_sorted(a.begin(), a.end()));
        }
    }
    // 二分搜索与答案二分
    {
        assert(firstTrue(0, 11, [](auto x) { return x * x >= 30; }) == 6);
        assert(equalRange({1, 2, 2}, 2) == make_pair(1, 3));
    }
    // 树、BST 与递归
    {
        TreeNode a{1}, b{3}, r{2, &a, &b};
        assert(bstFind(&r, 1) == &a && lca(&r, &a, &b) == &r && height(&r) == 2 &&
               levels(&r)[1].size() == 2);
    }
    // 堆与优先队列
    {
        Median m;
        m.add(2);
        m.add(5);
        assert(m.get() == 3.5 && topK({4, 1, 3}, 2)[0] == 3);
    }
    // 哈希与前缀和
    {
        assert(frequency(vector<int>{2, 2})[2] == 2 && prefix({3, 1})[2] == 4 &&
               countSum({-1, 1, 0}, 0) == 3 && rangeAdds(3, {{0, 2, 4}})[2] == 0);
    }
    // 邻接表、DFS 与 BFS
    {
        auto g = build(4, {{0, 1}, {1, 2}});
        vector<int> seen(4);
        dfs(g, 0, seen);
        assert(seen[2] && !seen[3] && bfs(g, {0})[2] == 2 &&
               gridBfs({{0, 1}, {0, 0}}, 0, 0)[1][1] == 2);
    }
    // 一维与二维动态规划
    {
        assert(lis({4, 1, 2, 2, 3}) == 3 && lcs("abc", "ac") == 2);
    }
    // 位运算
    {
        int n = 0;
        submasks(5, [&](auto) { ++n; });
        assert(n == 3 && lowbit(12) == 4 && popcount32(7) == 3);
    }
    // Kadane 最大连续子数组
    {
        auto s = kadane({-2, 3, -1, 4, -8});
        assert(s && s->sum == 6 && s->l == 1 && s->r == 4);
        assert(!kadane({}) && maxSubarray({-5, -2}) == -2 &&
               circularMax({5, -3, 5}) == 10 && circularMax({-4, -2}) == -2);
    }
    // 双指针与滑动窗口
    {
        assert(pairSum({1, 2, 5}, 7)->first == 1 && fixedMax({-3, -2, -1}, 2) == -3 &&
               longestUnique("abba") == 2 && shortestAtLeast({2, 1, 5}, 5) == 1);
    }
    // 单调栈与单调队列
    {
        assert(nextGreater({2, 2, 3})[0] == 2 && windowMax({3, 2, 1}, 2)[1] == 2);
    }
    // 子集、组合与排列
    {
        assert(subsets({1, 1, 2}).size() == 6 && subsets({1, 1, 2}, 2).size() == 2 &&
               permutations({1, 1, 2}).size() == 3);
    }
    // 前缀树
    {
        Trie t;
        t.insert("one");
        assert(t.contains("on", true) && !t.contains("on") && t.contains("one"));
    }
    // 并查集与线段树
    {
        DSU d(3);
        assert(d.join(1, 2) && !d.join(2, 1));
        SegTree s(5);
        s.assign(1, 3);
        s.assign(4, 7);
        assert(s.sum(1, 5) == 10 && s.sum(0, 4) == 3);
    }
    // 拓扑排序、最短路与最小生成树
    {
        assert(!topo({{1}, {0}}) && topo({{1}, {}})->front() == 0);
        Weighted g{{{1, 2}, {2, 9}}, {{0, 2}, {2, 3}}, {{0, 9}, {1, 3}}};
        assert(dijkstra(g, 0)[2] == 5 && prim(g) == 5 &&
               kruskal(3, {{2, 0, 1}, {9, 0, 2}, {3, 1, 2}}) == 5 && !prim(Weighted(2)));
    }
    // 背包、区间 DP 与状态机
    {
        assert(knapsack({{2, 3}}, 4) == 3 && knapsack({{2, 3}}, 4, true) == 6 &&
               mergeCost({1, 2, 3}) == 9 && profit({1, 4, 2, 6}, 1) == 5);
    }
    // 区间与贪心
    {
        assert(mergeIntervals({{1, 3}, {2, 4}, {4, 5}}).size() == 2 &&
               maxDisjoint({{1, 5}, {1, 2}, {2, 4}}) == 2);
    }
    // 数学与几何
    {
        vector<vector<int>> a{{1, 2}, {3, 4}};
        rotate90(a);
        assert(a[0][0] == 3 && cross({0, 0}, {1, 0}, {0, 1}) == 1 &&
               modPow(-2, 3, 5) == 2);
    }
    cout << "20 modules passed\n";
}
