# 面试前十分钟

## 先看约束

| 题目信号 | 首选模板 | 下笔前确认 |
|---|---|---|
| 最大连续和 | [Kadane](patterns/11_kadane.hpp) | 是否必须选一个，是否跨首尾 |
| 和恰好为 K，允许负数 | [前缀和计数](patterns/07_hash.hpp) | 空前缀出现一次，先查后加 |
| 有序、两数配对 | [双指针](patterns/12_window.hpp) | 和偏小移动左端 |
| 长度固定、窗口求和 | [滑窗](patterns/12_window.hpp) | 加右减左，负数也成立 |
| 最短满足、最长合法 | [变长窗口](patterns/12_window.hpp) | 收缩具有单调性吗 |
| 下一个更大、窗口最大 | [单调栈或队列](patterns/13_mono.hpp) | 严格还是非严格，存下标 |
| 最小可行值 | [二分](patterns/04_binary.hpp) | 判定必须先假后真 |
| 链表中点、环入口 | [快慢指针](patterns/02_list.hpp) | 偶数长度取哪个中点 |
| 层序、公共祖先 | [树](patterns/05_tree.hpp) | 每层固定队列长度，递归定义返回值 |
| 前 K 大、动态中位数 | [堆](patterns/06_heap.hpp) | 小根堆淘汰最小值 |
| 单词前缀 | [Trie](patterns/15_trie.hpp) | 完整单词需要终止标记 |
| 枚举所有方案 | [回溯](patterns/14_backtrack.hpp) | 同层去重，递归后撤销 |
| 网格、等权最短距离 | [BFS](patterns/08_graph.hpp) | 入队就标记，可多源 |
| 动态连通、动态区间和 | [并查集、线段树](patterns/16_range.hpp) | 删除边不能直接用普通并查集 |
| 依赖顺序、带权最短路、最小总连通成本 | [高级图](patterns/17_advanced_graph.hpp) | 拓扑判环，Dijkstra 要求非负边，MST 用无向图 |
| 最长递增、公共子序列 | [DP](patterns/09_dp.hpp) | 子序列允许跳过元素 |
| 物品取一次或无限次 | [背包](patterns/18_knapsack.hpp) | 一次倒序，无限正序 |
| 合并区间、最多活动 | [区间贪心](patterns/19_interval.hpp) | 前者按起点，后者按终点 |
| 方向、旋转、幂 | [数学](patterns/20_math.hpp) | 叉积用宽整数 |
| 集合状态 | [位操作](patterns/10_bits.hpp) | 移位位数小于类型宽度 |

## Python 思路如何落到 C++17

| Python | C++17 | 注意 |
|---|---|---|
| list.append / pop | v.push_back(x) / v.back(); v.pop_back() | pop_back 不返回值 |
| Counter | unordered_map<int,int> cnt; ++cnt[x]; | 只查存在性用 count，避免插入 |
| defaultdict(list) | unordered_map<int,vector<int>> g; g[u].push_back(v); | 访问缺失键会建空数组 |
| set | unordered_set<int> seen; seen.insert(x).second | 返回是否首次插入 |
| deque.popleft | q.front(); q.pop_front() | deque 两端均可增删 |
| heapq | priority_queue<int,vector<int>,greater<int>> q; | 默认堆为大根堆 |
| bisect_left / right | lower_bound / upper_bound | 返回迭代器，减 begin() 得下标 |
| sorted(key=...) | sort(v.begin(),v.end(),[](auto a,auto b){return a.second<b.second;}); | 严格比较，不能用 <= |
| sum(a) | accumulate(a.begin(),a.end(),0LL) | 初值控制累加类型 |
| None | optional<int> x = nullopt; | 判断有值后取 *x |
| path[:] | ans.push_back(path) | vector 按值拷贝 |
| a[l:r] | vector<int>(a.begin()+l,a.begin()+r) | 复制 O(r-l)，能传下标就传下标 |

## 二分答案，现场只改判定

```cpp
// 正整数数组，求最小正速度，使总耗时不超过 hours
auto ok = [&](long long speed) {
    long long used = 0;
    for (int x : a) used += (x + speed - 1) / speed;
    return used <= hours;
};
long long sentinel = 1LL + *std::max_element(a.begin(), a.end()); // a 非空
auto speed = nc::firstTrue(1, sentinel, ok);
if (speed == sentinel) return -1;
return speed;
```

## 提交前

用空输入、单元素、全负、重复、无解、答案在两端各试一次。递归深度可能达到十万时考虑显式栈。复杂度说明要计入排序、容器复制与递归栈。
