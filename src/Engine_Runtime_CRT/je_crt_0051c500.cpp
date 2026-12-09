// Function: je_crt_0051c500
// Address:  0x0051c500 (229 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:38:03.476Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051c500
/*
 * Notes:
 * Role / Subsystem:
 * `CGuiPanel::HitTest` performs hierarchical point hit-testing on a GUI container panel (`CGuiPanel`), first delegating bounding-box hit-testing to `CGuiPanelBase::HitTestBase` (`0x0051B770`) and then testing visible/interactive child widgets in reverse Z-order (topmost child first). Called by parent GUI dispatchers at `0x0052C610` and `0x0055C010`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): pointer to `CGuiPanel`.
 * - `nX` (`[esp+0x4]`), `nY` (`[esp+0x8]`): pointer coordinates in parent space (`ret 0x8`).
 * - `this + 0x04` (`m_nPosX`), `+0x08` (`m_nPosY`): panel origin subtracted from `(nX, nY)` to enter child-local coordinates.
 * - `this + 0x18` (`m_pHitElement`): cached pointer to the hit child element, cleared to `NULL` before testing children.
 * - `this + 0x30`: `CExoArrayList<CGuiElement*> m_aChildren` (`+0x30` count, `+0x34` capacity, `+0x38` element array).
 * - `CGuiElement`: virtual `HitTest(int32_t, int32_t)` at vtable `+0x24`, visibility/interactive flags bitmask at `+0x38` (bit `0x2` tested).
 * 
 * Algorithm & Edge Cases:
 * Calls `HitTestBase(nX, nY)` and resets `m_pHitElement = NULL`. If the panel itself was hit, shifts `(nX, nY)` into local space and iterates `i` downward from `m_aChildren.m_nNumElements - 1` to `0`. For each non-null child with `(m_nFlags & 0x2)` set, calls virtual `HitTest(nX, nY)`, stores the result in `m_pHitElement`, and breaks on the first non-null hit. Always returns the base `bHit` result.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /G7` spills `bHit` into the dead `nY` stack parameter slot (`[esp+0x14]`/`[esp+0x18]`), inlines `CExoArrayList::operator[]` with its `exobase.h:0x72B` bounds assertion three times per iteration, and emits `sub edi, 1` with `js`/`jns`, matching all 74 instructions with zero stack delta.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int32_t m_nNumElements;
    int32_t m_nArraySize;
    T* m_pElements;

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CGuiElement {
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0C();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1C();
    virtual void Pad20();
    virtual CGuiElement* HitTest(int32_t nX, int32_t nY);

    uint8_t m_pad04[0x34];
    uint32_t m_nFlags;
};

struct CGuiPanelBase {
    uint8_t m_pad00[0x4];
    int32_t m_nPosX;
    int32_t m_nPosY;
    uint8_t m_pad0C[0xC];
    CGuiElement* m_pHitElement;
    uint8_t m_pad1C[0x14];

    int32_t HitTestBase(int32_t nX, int32_t nY);
};

struct CGuiPanel : public CGuiPanelBase {
    CExoArrayList<CGuiElement*> m_aChildren;

    int32_t HitTest(int32_t nX, int32_t nY);
};

int32_t CGuiPanel::HitTest(int32_t nX, int32_t nY) {
    int32_t bHit = HitTestBase(nX, nY);
    m_pHitElement = 0;
    if (bHit) {
        nX -= m_nPosX;
        nY -= m_nPosY;
        for (int32_t i = m_aChildren.m_nNumElements - 1; i >= 0; --i) {
            if (m_aChildren[i] && (m_aChildren[i]->m_nFlags & 2)) {
                m_pHitElement = m_aChildren[i]->HitTest(nX, nY);
                if (m_pHitElement) {
                    break;
                }
            }
        }
    }
    return bHit;
}
