# NeetCode 算法工具箱 · C++17

[面试速查](CHEATSHEET.md) · [调用示例](test.cpp) · [Kadane 模板](patterns/11_kadane.hpp) · [路线图](https://neetcode.io/roadmap)

按算法复用。用题目中的约束选择模板，复制需要的函数和类型，再改判定条件或状态转移。这里是独立编写的中文学习笔记，参考两门课的公开主题，按学习依赖重排，包含面试扩展。未核实 2025-02 和 2022-09 的历史课表。

## 先试 Kadane

```cpp
#include "patterns/11_kadane.hpp"
#include <iostream>
int main() {
    std::vector<int> a{-2, 3, -1, 4, -8};
    if (auto s = nc::kadane(a)) {
        std::cout << s->sum << " [" << s->l << ", " << s->r << ")\n";
    }
}
```

输出 `6 [1, 4)`，对应 3、−1、4。只要和用 `nc::maxSubarray(a)`，允许跨首尾用 `nc::circularMax(a)`。空数组均返回 `std::nullopt`。

**面试怎么解释**　固定右端点后，左侧连续段只有两种选择，接上前一段，或从当前元素重新开始。前一段为负时直接丢掉。维护每个右端点的最优值，再取全局最大值。用首元素初始化，就能处理全负输入。

## 跟课路径 A · [Beginners](https://neetcode.io/courses/dsa-for-beginners/1)

### [数组、栈与队列](patterns/01_arrays.hpp)

`insertAt · compact · TwoStackQueue`

固定容量插入 O(n)，动态数组尾插均摊 O(1)，栈和队列取出前检查非空。

### [链表与快慢指针](patterns/02_list.hpp)

`reverseList · middle · cycleEntry · mergeLists`

反转、中点、判环、合并均为线性时间，额外空间 O(1)。反转和合并会改指针。

### [递归与排序](patterns/03_sort.hpp)

`insertionSort · mergeSort · quickSort · bucketSort`

插入排序 O(n²)，归并 O(n log n)，三路快排平均 O(n log n)、最坏 O(n²)，计数排序 O(n+k)。

### [二分搜索与答案二分](patterns/04_binary.hpp)

`firstTrue · equalRange`

O(log 区间长度) 次判断。先确定单调性，找不到时返回右端哨兵。

### [树、BST 与递归](patterns/05_tree.hpp)

`bstFind · height · lca · levels`

遍历 O(n)，递归栈 O(高度)，层序队列 O(最大宽度)，BST 查找 O(高度)。

### [子集、组合与排列](patterns/14_backtrack.hpp)

`subsets · permutations`

先排序再同层去重。输出所有子集最坏 O(n·2ⁿ)，全排列 O(n·n!)。

### [堆与优先队列](patterns/06_heap.hpp)

`topK · Median`

Top K 用小根堆保留最大 k 个，O(n log(k+1))。流式中位数插入 O(log n)、查询 O(1)。

### [哈希与前缀和](patterns/07_hash.hpp)

`frequency · prefix · countSum · rangeAdds`

频次统计、前缀和计数平均 O(n)。区间查询预处理 O(n)，每次 O(1)。

### [邻接表、DFS 与 BFS](patterns/08_graph.hpp)

`build · dfs · bfs · gridBfs`

遍历 O(V+E)，网格 O(行×列)。等权边最短路用 BFS，入队即标记。

### [一维与二维动态规划](patterns/09_dp.hpp)

`lis · lcs`

最长严格递增子序列 O(n log n)，最长公共子序列 O(mn) 时间、O(n) 空间。

### [位运算](patterns/10_bits.hpp)

`lowbit · popcount32 · submasks`

lowbit O(1)，枚举非空子掩码 O(2^置位数)。使用无符号数避免符号位问题。

## 跟课路径 B · [Advanced Algorithms](https://neetcode.io/courses/advanced-algorithms/0)

### [Kadane 最大连续子数组](patterns/11_kadane.hpp)

`kadane · maxSubarray · circularMax`

O(n) 时间、O(1) 额外空间。要求非空，空输入返回 nullopt。全负数不能默认答案为 0。

### [双指针与滑动窗口](patterns/12_window.hpp)

`pairSum · fixedMax · longestUnique · shortestAtLeast`

以下扫描均为 O(n)。最长窗口在非法时收缩，最短窗口在满足时收缩。

### [哈希与前缀和](patterns/07_hash.hpp)

`frequency · prefix · countSum · rangeAdds`

频次统计、前缀和计数平均 O(n)。区间查询预处理 O(n)，每次 O(1)。

### [单调栈与单调队列](patterns/13_mono.hpp)

`nextGreater · windowMax`

O(n)。存下标以计算距离或判断过期，每个下标最多进出各一次。

### [子集、组合与排列](patterns/14_backtrack.hpp)

`subsets · permutations`

先排序再同层去重。输出所有子集最坏 O(n·2ⁿ)，全排列 O(n·n!)。

### [前缀树](patterns/15_trie.hpp)

`Trie`

插入、查找 O(单词长度)。仅支持小写 a–z，节点池按下标引用。

### [并查集与线段树](patterns/16_range.hpp)

`DSU · SegTree`

并查集操作均摊 O(α(n))。线段树单点赋值、区间求和 O(log n)，建空树 O(n)。

### [堆与优先队列](patterns/06_heap.hpp)

`topK · Median`

Top K 用小根堆保留最大 k 个，O(n log(k+1))。流式中位数插入 O(log n)、查询 O(1)。

### [拓扑排序、最短路与最小生成树](patterns/17_advanced_graph.hpp)

`topo · dijkstra · prim · kruskal`

拓扑 O(V+E)，堆优化 Dijkstra 与 Prim 为 O(V+E log(E+1))，Kruskal 为 O(V+E log(E+1))。

### [背包、区间 DP 与状态机](patterns/18_knapsack.hpp)

`knapsack · mergeCost · profit`

背包 O(nC)，区间 DP O(n³) 时间 O(n²) 空间，状态机 O(n)。

## 路线图补充

### [区间与贪心](patterns/19_interval.hpp)

`mergeIntervals · maxDisjoint`

排序 O(n log n)。合并按起点排序，最多不相交区间按终点排序。

### [数学与几何](patterns/20_math.hpp)

`modPow · cross · rotate90`

快速幂 O(log e)，方向判断 O(1)，矩阵旋转 O(n²)。

## 本地运行

```sh
c++ -std=c++17 -Wall -Wextra test.cpp -o test && ./test
c++ -std=c++17 -Wall -Wextra check.cpp -o check && ./check
```

第一条覆盖 20 个模块。第二条用固定随机种子生成 3000 组输入，对照枚举结果和标准库排序。测试依赖 assert，编译时保留断言。

头文件在 `nc` 命名空间内。力扣里已有节点类型时跳过相应结构体定义。只复制函数时补齐标准库头文件和 `std::` 限定，Kruskal 还要复制 DSU。默认下标从 0 开始，区间左闭右开，调用者保证索引有效、大小适合 int、累加和适合 long long。
