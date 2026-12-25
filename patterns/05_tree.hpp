#pragma once
#include <algorithm>
#include <queue>
#include <vector>
// 树、BST 与递归。遍历 O(n)，递归栈 O(高度)，层序队列 O(最大宽度)，BST 查找 O(高度)。
namespace nc {
using namespace std;
struct TreeNode {
    int val;
    TreeNode *left = nullptr, *right = nullptr;
};
inline TreeNode *bstFind(TreeNode *p, int x) {
    while (p && p->val != x)
        p = x < p->val ? p->left : p->right;
    return p;
}
// 后序：先拿左右子树结果，再组合。空树高度为 0。
inline int height(TreeNode *p) {
    if (!p)
        return 0;
    return 1 + max(height(p->left), height(p->right));
}
// 两个目标都存在，用指针区分同值节点
inline TreeNode *lca(TreeNode *p, TreeNode *a, TreeNode *b) {
    if (!p || p == a || p == b)
        return p;
    auto l = lca(p->left, a, b), r = lca(p->right, a, b);
    return l && r ? p : (l ? l : r);
}
inline vector<vector<int>> levels(TreeNode *root) {
    vector<vector<int>> ans;
    queue<TreeNode *> q;
    if (root)
        q.push(root);
    while (!q.empty()) {
        ans.emplace_back();
        for (int n = q.size(); n; --n) {
            auto p = q.front();
            q.pop();
            ans.back().push_back(p->val);
            if (p->left)
                q.push(p->left);
            if (p->right)
                q.push(p->right);
        }
    }
    return ans;
}
} // namespace nc
