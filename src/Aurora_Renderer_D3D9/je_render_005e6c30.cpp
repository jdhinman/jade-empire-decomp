// Function: je_render_005e6c30
// Address:  0x005e6c30 (98 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T03:12:54.742Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e6c30
/*
 * Notes:
 * Sort predicate for Jade Empire's render queue. Each argument is a pointer to a slot holding a node pointer. The node's sort key is a 16-bit value at +0xF4 of a descriptor reached through the pointer at node+0x04; equal keys fall back to a state field at node+0x138, where state 2 ranks after non-2 states (a state-2 node loses to a plain node, two state-2 nodes fall through), and anything still equal is ordered by node address so the comparator is a strict total order suitable for qsort. Returns -1 when the first node sorts earlier, 1 otherwise. It is a pure function with no globals, so it can be reused for any node list; the address tie-breaker means ordering among fully-equal nodes is not stable across runs.
 */

#include "je_common.h"

// A render-queue node carries a sort key on an attached descriptor and a
// small state field that marks whether it is currently interactive.
struct CNodeBase {
    char m_pad00[0xF4];
    short m_nKey;              // 0xF4
};

struct CNode {
    char m_pad00[4];
    CNodeBase *m_pBase;        // 0x04
    char m_pad08[0x130];
    int m_nField138;           // 0x138
};

// Orders two queue nodes: sort key first, then interactive state (2 sorts
// last among equals), then the node address as the final tie-breaker.
int __cdecl sub_5E6C30(CNode **a1, CNode **b1)
{
    CNode *v2 = *a1;
    CNode *v3 = *b1;
    CNodeBase *p2 = v2->m_pBase;
    CNodeBase *p3 = v3->m_pBase;
    if (p2->m_nKey < p3->m_nKey)
        return -1;
    if (p2->m_nKey > p3->m_nKey)
        return 1;
    if (v2->m_nField138 != 2 && v3->m_nField138 == 2)
        return -1;
    if (v2->m_nField138 == 2 && v3->m_nField138 != 2)
        return 1;
    return v2 < v3 ? -1 : 1;
}
