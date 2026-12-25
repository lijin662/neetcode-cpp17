#pragma once
#include <cstdint>
// 位运算。lowbit O(1)，枚举非空子掩码 O(2^置位数)。使用无符号数避免符号位问题。
namespace nc {
using namespace std;
inline uint32_t lowbit(uint32_t x) { return x & (-x); }
inline int popcount32(uint32_t x) {
    int k = 0;
    while (x) {
        x &= x - 1;
        ++k;
    }
    return k;
}
template <class F> void submasks(uint32_t mask, F visit) {
    for (auto s = mask; s; s = (s - 1) & mask)
        visit(s);
}
} // namespace nc
