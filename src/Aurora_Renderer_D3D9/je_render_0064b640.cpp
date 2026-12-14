// Function: je_render_0064b640
// Address:  0x0064b640 (163 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:49:09.105Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064b640
/*
 * Notes:
 * CompareRenderNodes (0x0064b640, 163 bytes) is a qsort-compatible comparator for sorting renderable nodes by priority flag bit 0x2, alpha/opacity value (+0x84), camera depth (+0x50) for translucent nodes, and pointer address tie-breaking.
 * 
 * Parameters & Key Fields:
 * - pElemA, pElemB (const void*): Pointers to SRenderSortNode* array entries.
 * - SRenderSortNode::m_fDepth (+0x50, float): View-space depth used to back-to-front sort translucent objects.
 * - SRenderSortNode::m_nFlags (+0x74, unsigned int): Bit 1 (0x2) marks high-priority nodes sorted ahead of others.
 * - SRenderSortNode::m_fAlpha (+0x84, float): Opacity/alpha threshold compared against 1.0 (double constant at 0x0070f380).
 * 
 * Algorithm & Side Effects:
 * 1. Nodes with flag bit 0x2 set sort strictly before nodes without it (-1 / +1).
 * 2. If pA->m_fAlpha < pB->m_fAlpha, returns +1 when pB->m_fAlpha < 1.0 and pA->m_fDepth > pB->m_fDepth, otherwise -1.
 * 3. If pA->m_fAlpha > pB->m_fAlpha, returns -1 when pA->m_fAlpha < 1.0 and pB->m_fDepth > pA->m_fDepth, otherwise +1.
 * 4. Ties break deterministically on pointer order: (pB < pA) ? 1 : -1.
 * 
 * Compiler & Codegen Notes:
 * - Leaf comparator with zero stack frame and no callee-saved registers; final pointer tie-break lowers to cmp ecx, edx; sbb eax, eax; and eax, 2; add eax, -1.
 */

#include "je_common.h"

struct SRenderSortNode {
    unsigned char m_pad00[0x50];
    float m_fDepth;
    unsigned char m_pad54[0x20];
    unsigned int m_nFlags;
    unsigned char m_pad78[0x0C];
    float m_fAlpha;
};

int __cdecl CompareRenderNodes(const void* pElemA, const void* pElemB) {
    const SRenderSortNode* pA = *(const SRenderSortNode* const*)pElemA;
    const SRenderSortNode* pB = *(const SRenderSortNode* const*)pElemB;

    if ((pA->m_nFlags & 2) && !(pB->m_nFlags & 2)) {
        return -1;
    }
    if (!(pA->m_nFlags & 2) && (pB->m_nFlags & 2)) {
        return 1;
    }

    if (pA->m_fAlpha < pB->m_fAlpha) {
        if (pB->m_fAlpha < 1.0 && pA->m_fDepth > pB->m_fDepth) {
            return 1;
        } else {
            return -1;
        }
    } else if (pA->m_fAlpha > pB->m_fAlpha) {
        if (pA->m_fAlpha < 1.0 && pB->m_fDepth > pA->m_fDepth) {
            return -1;
        } else {
            return 1;
        }
    } else {
        return (pB < pA) ? 1 : -1;
    }
}
