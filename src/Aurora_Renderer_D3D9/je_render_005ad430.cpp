// Function: je_render_005ad430
// Address:  0x005ad430 (912 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:52:56.283Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ad430
/*
 * Notes:
 * CollectLightParts (VA 0x005ad430, 912 bytes, Aurora_Renderer_D3D9.cpp) recursively walks an Aurora model `CAurPart` hierarchy and appends every part satisfying the virtual subtype predicate at vtable slot 19 (+0x4c) into a `CExoArrayList<CAurPart*>`.
 * 
 * Parameters & Key Struct Layout:
 * - `pPart` (`CAurPart*`, stack +0x04): model hierarchy node with virtual table (+0x00, slot 19 at +0x4c returning the subtype pointer or NULL) and embedded `CExoArrayList<CAurPart*> m_aChildren` (+0x2c: `m_pElements` +0x2c, `m_nNumElements` +0x30, `m_nArraySize` +0x34).
 * - `pOutList` (`CExoArrayList<CAurPart*>*`, stack +0x08): dynamic pointer array (`m_pElements` +0x00, `m_nNumElements` +0x04, `m_nArraySize` +0x08).
 * 
 * Algorithm & Side Effects:
 * 1. Invokes `pLight = pPart->AsLightPart()` via virtual slot +0x4c; if non-null, appends `pLight` to `*pOutList` (doubling capacity via `Allocate(n ? n*2 : 8)` when full).
 * 2. Iterates `i` from `0` to `pPart->m_aChildren.m_nNumElements - 1` and recursively invokes `CollectLightParts(pPart->m_aChildren[i], pOutList)`.
 * 
 * Compiler Codegen Notes:
 * Free `__cdecl` function compiled in MSVC 7.1 `/O2` with `#pragma inline_recursion(on)` and `#pragma inline_depth(10)`. Ten recursive traversal levels expand inline (frame size `0x4c`). `CExoArrayList::Add` expands inline at depth 0 and calls out-of-line `Add(const T&)` at depths 1..10, while `CExoArrayList::operator[]` expands inline at depths 0..9 and calls out-of-line `operator[]` (`0x4b9510`) at depth 10 before the direct recursive self-call.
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
    virtual CAurPart* AsLightPart() = 0;

    uint8_t m_pad04[0x28];
    CExoArrayList<CAurPart*> m_aChildren;
};

void CollectLightParts(CAurPart* pPart, CExoArrayList<CAurPart*>* pOutList) {
    CAurPart* pLight = pPart->AsLightPart();
    if (pLight) {
        pOutList->Add(pLight);
    }
    for (int i = 0; i < pPart->m_aChildren.m_nNumElements; ++i) {
        CollectLightParts(pPart->m_aChildren[i], pOutList);
    }
}
