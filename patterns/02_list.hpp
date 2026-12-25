#pragma once
#include <algorithm>
// 链表与快慢指针。反转、中点、判环、合并均为线性时间，额外空间 O(1)。反转和合并会改指针。
namespace nc {
using namespace std;
// 力扣已有 ListNode 时只复制函数。除 cycleEntry 外均要求无环。
struct ListNode {
    int val;
    ListNode *next = nullptr;
};
inline ListNode *reverseList(ListNode *head) {
    ListNode *prev = nullptr;
    while (head) {
        auto next = head->next;
        head->next = prev;
        prev = head;
        head = next;
    }
    return prev;
}
// 偶数长度返回右中点
inline ListNode *middle(ListNode *h) {
    auto f = h;
    while (f && f->next) {
        f = f->next->next;
        h = h->next;
    }
    return h;
}
inline ListNode *cycleEntry(ListNode *h) {
    auto s = h, f = h;
    while (f && f->next) {
        s = s->next;
        f = f->next->next;
        if (s == f) {
            while (s != h) {
                s = s->next;
                h = h->next;
            }
            return h;
        }
    }
    return nullptr;
}
// 两条升序链表不能共享节点
inline ListNode *mergeLists(ListNode *a, ListNode *b) {
    ListNode dummy{0};
    auto t = &dummy;
    while (a && b) {
        auto &p = a->val <= b->val ? a : b;
        t->next = p;
        p = p->next;
        t = t->next;
    }
    t->next = a ? a : b;
    return dummy.next;
}
} // namespace nc
