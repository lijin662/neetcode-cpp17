#pragma once
#include <array>
#include <string_view>
#include <vector>
// 前缀树。插入、查找 O(单词长度)。仅支持小写 a–z，节点池按下标引用。
namespace nc {
using namespace std;
struct Trie {
    struct Node {
        array<int, 26> next{};
        bool end = false;
    };
    vector<Node> t{Node{}};
    void insert(string_view s) {
        int u = 0;
        for (char c : s) {
            int i = c - 'a';
            if (!t[u].next.at(i)) {
                t[u].next[i] = t.size();
                t.emplace_back();
            }
            u = t[u].next[i];
        }
        t[u].end = true;
    }
    bool contains(string_view s, bool prefixOnly = false) const {
        int u = 0;
        for (char c : s) {
            u = t[u].next.at(c - 'a');
            if (!u)
                return false;
        }
        return prefixOnly || t[u].end;
    }
};
} // namespace nc
