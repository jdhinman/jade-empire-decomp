// Function: je_render_005aeaa0
// Address:  0x005aeaa0 (912 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:09:53.430Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005aeaa0
/*
 * Notes:
 * CollectEmitterParts (0x005aeaa0, 912 bytes, __cdecl) is a recursive depth-first scene-graph traversal helper in the Aurora rendering subsystem that collects all CAurPart hierarchy nodes matching the virtual downcast at vtable slot 31 (+0x7C, AsEmitterPart) into a caller-supplied CExoArrayList<CAurPart*>.
 * 
 * Parameters and key layout:
 * - pPart (esp+0x58): root CAurPart* node to inspect and traverse recursively.
 * - pOutList (esp+0x60): output CExoArrayList<CAurPart*>* (m_pElements at +0x00, m_nNumElements at +0x04, m_nArraySize at +0x08).
 * - CAurPart::m_aChildren (+0x2C): embedded CExoArrayList<CAurPart*> holding child pointers (elements at +0x2C, count at +0x30, capacity at +0x34).
 * 
 * Algorithm and side effects:
 * 1. Calls pPart->AsEmitterPart() via vtable +0x7C; if non-null, appends the returned pointer to pOutList using CExoArrayList::Add (doubling capacity from 8 when m_nNumElements == m_nArraySize via Allocate).
 * 2. Iterates i = 0 .. pPart->m_aChildren.m_nNumElements - 1 and recurses on each child node in pre-order depth-first sequence.
 * 3. No null check is performed on pPart or pOutList, so callers must pass valid non-null pointers.
 * 
 * Compiler codegen details:
 * Compiled with MSVC 7.1 (/O2 /Ob2) under #pragma inline_recursion(on) and #pragma inline_depth(10), unrolling 9 levels of self-recursion directly inside a 0x4C-byte stack frame before falling back to an out-of-line recursive call at the deepest level, while inlining CExoArrayList::Add at depth 0 and calling out-of-line Add at deeper inlined levels.
 */

#include "je_common.h"

#pragma inline_recursion(on)
#pragma inline_depth(10)

template <class T>
class CExoArrayList {
public:
    T* m_pElements;
    int m_nNumElements;
    int m_nArraySize;

    void Allocate(int nSize);

    void Add(const T& item) {
        if (m_nNumElements == m_nArraySize) {
            Allocate(m_nArraySize ? m_nArraySize * 2 : 8);
        }
        m_pElements[m_nNumElements++] = item;
    }

    T& operator[](int nIndex) {
        return m_pElements[nIndex];
    }
};

class CAurPart {
public:
    virtual void VPad00() = 0;
    virtual void VPad01() = 0;
    virtual void VPad02() = 0;
    virtual void VPad03() = 0;
    virtual void VPad04() = 0;
    virtual void VPad05() = 0;
    virtual void VPad06() = 0;
    virtual void VPad07() = 0;
    virtual void VPad08() = 0;
    virtual void VPad09() = 0;
    virtual void VPad10() = 0;
    virtual void VPad11() = 0;
    virtual void VPad12() = 0;
    virtual void VPad13() = 0;
    virtual void VPad14() = 0;
    virtual void VPad15() = 0;
    virtual void VPad16() = 0;
    virtual void VPad17() = 0;
    virtual void VPad18() = 0;
    virtual void VPad19() = 0;
    virtual void VPad20() = 0;
    virtual void VPad21() = 0;
    virtual void VPad22() = 0;
    virtual void VPad23() = 0;
    virtual void VPad24() = 0;
    virtual void VPad25() = 0;
    virtual void VPad26() = 0;
    virtual void VPad27() = 0;
    virtual void VPad28() = 0;
    virtual void VPad29() = 0;
    virtual void VPad30() = 0;
    virtual CAurPart* AsEmitterPart() = 0;

    uint8_t m_pad04[0x28];
    CExoArrayList<CAurPart*> m_aChildren;
};

void CollectEmitterParts(CAurPart* pPart, CExoArrayList<CAurPart*>* pOutList) {
    CAurPart* pTyped = pPart->AsEmitterPart();
    if (pTyped) {
        pOutList->Add(pTyped);
    }
    for (int i = 0; i < pPart->m_aChildren.m_nNumElements; ++i) {
        CollectEmitterParts(pPart->m_aChildren[i], pOutList);
    }
}
