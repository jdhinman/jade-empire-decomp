// Function: je_render_005ae3a0
// Address:  0x005ae3a0 (870 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:27:24.558Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ae3a0
/*
 * Notes:
 * CollectSpecialParts (VA 0x005ae3a0, 870 bytes, Aurora_Renderer_D3D9.cpp) recursively walks an Aurora model `CAurPart` subtree and collects all parts matching a virtual subtype predicate (vtable slot 30, offset +0x78) into a `CExoArrayList<CAurPart*>`.
 * 
 * Parameters & Key Struct Layout:
 * - `pPart` (`CAurPart*`, stack arg +0x04): current hierarchy node with virtual table (+0x00, slot 30 at +0x78 returning the typed part pointer or NULL), child pointer array `m_pChildren` (+0x2c), child count `m_nNumChildren` (+0x30), and parent pointer `m_pParent` (+0x34).
 * - `pOutList` (`CExoArrayList<CAurPart*>*`, stack arg +0x08): dynamic pointer array (`m_pElements` +0x00, `m_nNumElements` +0x04, `m_nArraySize` +0x08).
 * - `bIncludeNested` (`bool`, stack arg +0x0c): when false, skips any matching part whose immediate parent `m_pParent` also satisfies the virtual predicate (collecting only top-level matching roots); when true, collects all matching nodes regardless of parent type.
 * 
 * Algorithm & Side Effects:
 * 1. Evaluates `pMatch = pPart->AsEmitterOrSpecialPart()` via virtual call at vtable `+0x78`.
 * 2. If `pMatch` is non-null and either `bIncludeNested` is true, `pMatch->m_pParent` is null, or `pMatch->m_pParent->AsEmitterOrSpecialPart()` is null, appends `pMatch` to `*pOutList` (growing capacity via `Allocate(n ? n*2 : 8)` as needed).
 * 3. Iterates `i` from `0` to `pPart->m_nNumChildren - 1` and recurses on `pPart->m_pChildren[i]`.
 * 
 * Compiler Codegen Notes:
 * Free `__cdecl` function compiled with MSVC 7.1 `/O2` under `#pragma inline_recursion(on)` and `#pragma inline_depth(7)`, unrolling 7 recursive traversal levels inline (frame size `0x30`) before emitting the direct self-call at depth 7. `CExoArrayList::Add` expands inline at depth 0 and invokes the out-of-line `Add(const T&)` instantiation via a stack temporary at depths 1..7.
 */

#include "je_common.h"

#pragma inline_recursion(on)
#pragma inline_depth(7)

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
    virtual CAurPart* AsEmitterOrSpecialPart() = 0;

    uint8_t m_pad04[0x28];
    CAurPart** m_pChildren;
    int m_nNumChildren;
    CAurPart* m_pParent;
};

void CollectSpecialParts(CAurPart* pPart, CExoArrayList<CAurPart*>* pOutList, bool bIncludeNested) {
    CAurPart* pMatch = pPart->AsEmitterOrSpecialPart();
    if (pMatch) {
        if (bIncludeNested || !pMatch->m_pParent || !pMatch->m_pParent->AsEmitterOrSpecialPart()) {
            pOutList->Add(pMatch);
        }
    }
    for (int i = 0; i < pPart->m_nNumChildren; ++i) {
        CollectSpecialParts(pPart->m_pChildren[i], pOutList, bIncludeNested);
    }
}
