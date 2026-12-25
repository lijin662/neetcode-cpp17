#pragma once
#include <algorithm>
#include <vector>
// 子集、组合与排列。先排序再同层去重。输出所有子集最坏 O(n·2ⁿ)，全排列 O(n·n!)。
namespace nc {
using namespace std;
// k=-1 枚举全部子集，k>=0 只枚举大小为 k 的组合
inline vector<vector<int>> subsets(vector<int> a, int k = -1) {
    sort(a.begin(), a.end());
    vector<vector<int>> ans;
    vector<int> path;
    auto go = [&](auto &&self, int start) -> void {
        if (k < 0 || int(path.size()) == k)
            ans.push_back(path);
        if (int(path.size()) == k)
            return;
        for (int i = start; i < int(a.size()); ++i) {
            if (i > start && a[i] == a[i - 1])
                continue;
            path.push_back(a[i]);
            self(self, i + 1);
            path.pop_back();
        }
    };
    go(go, 0);
    return ans;
}
inline vector<vector<int>> permutations(vector<int> a) {
    sort(a.begin(), a.end());
    vector<vector<int>> ans;
    vector<int> path, used(a.size());
    auto go = [&](auto &&self) -> void {
        if (path.size() == a.size()) {
            ans.push_back(path);
            return;
        }
        for (int i = 0; i < int(a.size()); ++i) {
            if (used[i] || (i && a[i] == a[i - 1] && !used[i - 1]))
                continue;
            used[i] = 1;
            path.push_back(a[i]);
            self(self);
            path.pop_back();
            used[i] = 0;
        }
    };
    go(go);
    return ans;
}
} // namespace nc
