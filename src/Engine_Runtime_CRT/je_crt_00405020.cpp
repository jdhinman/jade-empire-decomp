// Function: je_crt_00405020
// Address:  0x00405020 (139 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T01:14:52.273Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00405020
/*
 * Notes:
 * Purpose: resolves a node index in a flat binary tree (or decision graph) by asking an owner object whether to descend left and/or right. Signature: int CTree::Resolve(int nIndex, CTreeObj* pObj), __thiscall, ret 8. Layout: CTree { CTreeNode* m_pNodes (+0); int m_nCount (+4); }. Each CTreeNode is 0x50 bytes, with the left child index at +0x14 and the right child index at +0x18; -1 marks no child. Behaviour: a null pObj returns nIndex unchanged (pass-through). An out-of-range index (negative or >= m_nCount) returns -1. If pObj->m_bEnabled (+0x588) is non-zero and pObj->CanDescendLeft() (0x004b88e0) is true, it recurses into the left child and replaces nIndex with the result. It then asks pObj->CanDescendRight() (0x00404fb0, no enabled gate) and recurses into the right child of the possibly updated node. Edge cases: the right-child lookup uses the index returned by the left recursion, so a left descent that returns -1 makes the right lookup read m_pNodes[-1]. There is no bounds re-check, so modders must keep left subtrees from returning -1 when right descent is possible. Compiler notes: MSVC 2003 /O2 shrink-wraps esi after the null early-out, and the stride-0x50 index uses lea [i+i*4]; shl 4. Callers: 0x004050b0..0x004051a0 (thin wrappers).
 */

struct CTreeObj { char m_aPad[0x588]; int m_bEnabled; int CanDescendLeft(); int CanDescendRight(); };
struct CTreeNode { char m_aPad[0x14]; int m_nLeft; int m_nRight; char m_aPad2[0x50 - 0x1c]; };
struct CTree {
    CTreeNode* m_pNodes;
    int m_nCount;
    int Resolve(int nIndex, CTreeObj* pObj);
};
int CTree::Resolve(int nIndex, CTreeObj* pObj)
{
    if (pObj == 0) return nIndex;
    if (nIndex < 0 || nIndex >= m_nCount) return -1;
    if (pObj->m_bEnabled != 0 && pObj->CanDescendLeft()) {
        int nLeft = m_pNodes[nIndex].m_nLeft;
        if (nLeft != -1) nIndex = Resolve(nLeft, pObj);
    }
    if (pObj->CanDescendRight()) {
        int nRight = m_pNodes[nIndex].m_nRight;
        if (nRight != -1) nIndex = Resolve(nRight, pObj);
    }
    return nIndex;
}
