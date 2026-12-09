// Function: je_render_005ae710
// Address:  0x005ae710 (912 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:53:11.509Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ae710
/*
 * Notes:
 * CollectReferenceParts (VA 0x005ae710, 912 bytes, Aurora_Renderer_D3D9.cpp) recursively walks an Aurora model `CAurPart` hierarchy and appends every part satisfying the virtual subtype predicate at vtable slot 26 (+0x68) into a `CExoArrayList<CAurPart*>`.
 * 
 * Parameters & Key Struct Layout:
 * - `pPart` (`CAurPart*`, stack +0x04): model hierarchy node with virtual table (+0x00, slot 26 at +0x68 returning the subtype pointer or NULL) and embedded `CExoArrayList<CAurPart*> m_aChildren` (+0x2c: `m_pElements` +0x2c, `m_nNumElements` +0x30, `m_nArraySize` +0x34).
 * - `pOutList` (`CExoArrayList<CAurPart*>*`, stack +0x08): dynamic pointer array (`m_pElements` +0x00, `m_nNumElements` +0x04, `m_nArraySize` +0x08).
 * 
 * Algorithm & Side Effects:
 * 1. Invokes `pRef = pPart->AsReferencePart()` via virtual slot +0x68; if non-null, appends `pRef` to `*pOutList` (growing capacity via `Allocate(n ? n*2 : 8)` when full).
 * 2. Iterates `i` from `0` to `pPart->m_aChildren.m_nNumElements - 1` and recursively invokes `CollectReferenceParts(pPart->m_aChildren[i], pOutList)`.
 * 
 * Compiler Codegen Notes:
 * Exact codegen twin of `CollectLightParts` (0x005ad430), differing only in virtual slot offset (+0x68 vs +0x4c). Compiled in MSVC 7.1 `/O2` with `#pragma inline_recursion(on)` and `#pragma inline_depth(10)`, unrolling 10 recursive traversal levels inline (frame size `0x4c`), inlining `Add` at depth 0 and `operator[]` at depths 0..9 before invoking out-of-line `operator[]` (`0x4b9510`) and the direct recursive call at depth 10.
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
    virtual CAurPart* AsReferencePart() = 0;

    uint8_t m_pad04[0x28];
    CExoArrayList<CAurPart*> m_aChildren;
};

void CollectReferenceParts(CAurPart* pPart, CExoArrayList<CAurPart*>* pOutList) {
    CAurPart* pRef = pPart->AsReferencePart();
    if (pRef) {
        pOutList->Add(pRef);
    }
    for (int i = 0; i < pPart->m_aChildren.m_nNumElements; ++i) {
        CollectReferenceParts(pPart->m_aChildren[i], pOutList);
    }
}
