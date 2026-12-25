#pragma once
#include <algorithm>
#include <utility>
#include <vector>
// 递归与排序。插入排序 O(n²)，归并 O(n log n)，三路快排平均 O(n log n)、最坏
// O(n²)，计数排序 O(n+k)。
namespace nc {
using namespace std;
inline void insertionSort(vector<int> &a) {
    for (int i = 1; i < int(a.size()); ++i) {
        int x = a[i], j = i;
        while (j && a[j - 1] > x) {
            a[j] = a[j - 1];
            --j;
        }
        a[j] = x;
    }
}
// 区间 [l,r)，临时数组只分配一次，适合改成统计逆序对
inline void mergeSort(vector<int> &a) {
    vector<int> tmp(a.size());
    auto rec = [&](auto &&self, int l, int r) -> void {
        if (r - l < 2)
            return;
        int m = l + (r - l) / 2;
        self(self, l, m);
        self(self, m, r);
        int i = l, j = m;
        for (int k = l; k < r; ++k) {
            if (j == r || (i < m && a[i] <= a[j]))
                tmp[k] = a[i++];
            else
                tmp[k] = a[j++]; // 统计逆序对时在这里加 m-i
        }
        copy(tmp.begin() + l, tmp.begin() + r, a.begin() + l);
    };
    rec(rec, 0, a.size());
}
inline void quickSort(vector<int> &a, int l, int r) {
    if (r - l < 2)
        return;
    int x = a[l + (r - l) / 2], i = l, j = l, k = r;
    while (j < k) {
        if (a[j] < x)
            swap(a[i++], a[j++]);
        else if (a[j] > x)
            swap(a[j], a[--k]);
        else
            ++j;
    }
    quickSort(a, l, i);
    quickSort(a, k, r);
}
// 小值域 [0,k)
inline void bucketSort(vector<int> &a, int k) {
    vector<int> cnt(k);
    for (int x : a)
        ++cnt.at(x);
    int i = 0;
    for (int x = 0; x < k; ++x)
        for (int j = 0; j < cnt[x]; ++j)
            a[i++] = x;
}
} // namespace nc
