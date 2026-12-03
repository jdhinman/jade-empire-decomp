// Function: je_render_00646740
// Address:  0x00646740 (83 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:40:00.251Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00646740
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall range-erase method (VA 0x00646740, 83 bytes, ret 0xc), matching std::list::erase(iterator first, iterator last) in a Dinkumware-style doubly-linked sentinel list. On RenderList (ECX), +0x00 and +0x04 hold 4-byte header/allocator padding and +0x08 holds m_pHead (sentinel ListNode*), where ListNode has m_pNext at +0x00 and m_pPrev at +0x04. Because ListIter defines a non-trivial constructor ListIter(ListNode*), MSVC returns it via a hidden first stack pointer (3 stack args total, ret 0xc) and stores the node pointer into *ret. Fast path: if first == m_pHead->m_pNext and last == m_pHead, it calls Clear() (je_render_006466b0) and returns ListIter(m_pHead->m_pNext). Partial/empty path: while first != last, post-increment advances esi via [esi] before calling EraseOne (je_crt_006438e0) while reusing the dead first stack slot for the ignored return temporary; an empty range (first == last) exits immediately and writes first into *ret.
 */

#include "je_common.h"

struct ListNode {
    ListNode* m_pNext;
    ListNode* m_pPrev;
};

struct ListIter {
    ListNode* m_pNode;
    ListIter(ListNode* p) : m_pNode(p) {}
    ListIter& operator++() { m_pNode = m_pNode->m_pNext; return *this; }
    ListIter operator++(int) { ListIter tmp = *this; ++(*this); return tmp; }
    bool operator==(const ListIter& o) const { return m_pNode == o.m_pNode; }
    bool operator!=(const ListIter& o) const { return m_pNode != o.m_pNode; }
};

struct RenderList {
    uint32_t m_pad0;
    uint32_t m_pad4;
    ListNode* m_pHead;

    void Clear();
    ListIter EraseOne(ListIter it);
    ListIter sub_00646740(ListIter first, ListIter last);
};

ListIter RenderList::sub_00646740(ListIter first, ListIter last) {
    if (first.m_pNode == m_pHead->m_pNext && last.m_pNode == m_pHead) {
        Clear();
        return ListIter(m_pHead->m_pNext);
    }
    while (first != last) {
        EraseOne(first++);
    }
    return first;
}
