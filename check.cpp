#include "patterns/03_sort.hpp"
#include "patterns/11_kadane.hpp"
#include "patterns/12_window.hpp"
#include "patterns/13_mono.hpp"
#include <iostream>
#include <random>
using namespace nc;
int main() {
    mt19937 rng(42);
    for (int trial = 0; trial < 3000; ++trial) {
        int n = 1 + rng() % 25;
        vector<int> a(n);
        for (int &x : a)
            x = int(rng() % 31) - 15;
        auto sorted = a;
        sort(sorted.begin(), sorted.end());
        auto v = a;
        quickSort(v, 0, n);
        assert(v == sorted);
        v = a;
        mergeSort(v);
        assert(v == sorted);
        v = a;
        insertionSort(v);
        assert(v == sorted);
        long long ordinary = a[0], circle = a[0],
                  fixed = numeric_limits<long long>::lowest();
        int k = 1 + rng() % n;
        auto maxima = windowMax(a, k);
        for (int i = 0; i < n; ++i) {
            long long sum = 0;
            for (int j = 0; j < n; ++j) {
                sum += a[(i + j) % n];
                circle = max(circle, sum);
                if (i + j < n) {
                    ordinary = max(ordinary, sum);
                    if (j + 1 == k) {
                        fixed = max(fixed, sum);
                        assert(maxima[i] ==
                               *max_element(a.begin() + i, a.begin() + i + k));
                    }
                }
            }
        }
        auto res = kadane(a).value();
        assert(res.l >= 0 && res.l < res.r && res.r <= n && res.sum == ordinary);
        assert(accumulate(a.begin() + res.l, a.begin() + res.r, 0LL) == ordinary);
        assert(circularMax(a) == circle && fixedMax(a, k) == fixed);
    }
    cout << "3000 randomized cases passed\n";
}
