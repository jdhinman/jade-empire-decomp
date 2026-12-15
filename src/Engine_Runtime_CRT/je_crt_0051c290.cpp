// Function: je_crt_0051c290
// Address:  0x0051c290 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:47:15.214Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051c290
/*
 * Notes:
 * Recursive GUI coordinate transformation helper (`CGuiManager::SubtractControlHierarchyOffset`) in `Engine_Runtime_CRT.cpp`, called by UI input and layout routines to convert screen-space coordinates into a control's local coordinate frame.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`, preserved in `ebp`): `CGuiManager*` owning the recursive transform method.
 * - `pControl` (`[esp+4]`, held in `esi`): `CGuiControl*` with `m_nPosX` at `+0x04`, `m_nPosY` at `+0x08`, and virtual `GetParentLink()` at vtable offset `+0x14` (slot 5).
 * - `pX` (`[esp+8]`, held in `ebx`) and `pY` (`[esp+0xc]`, held in `edi`): pointers to integer X/Y coordinates updated in place.
 * - `CGuiParentLink`: holds `CGuiControl* m_pParentControl` at offset `+0x28`.
 * 
 * Algorithm & Edge Cases:
 * Returns immediately if `pControl` is null. Otherwise queries `pControl->GetParentLink()`; when non-null, re-fetches `pLink = pControl->GetParentLink()` and recurses on `pLink->m_pParentControl` before subtracting `pControl->m_nPosX` from `*pX` and `pControl->m_nPosY` from `*pY` (post-order parent-to-child accumulation).
 * 
 * Compiler Codegen:
 * Compiled as `__thiscall` (`ret 0xc`), saving `ebp`/`esi` upfront and lazily pushing `ebx`/`edi` only when `pControl != 0`. Caching `pLink` in a local before the recursive call both orders `push edi`/`push ebx` after the virtual call and aligns MSVC 7.1's scratch register phase to `ecx`/`edx` for the final subtractions.
 */

#include "je_common.h"

class CGuiControl;

struct CGuiParentLink {
    unsigned char m_pad00[0x28];
    CGuiControl* m_pParentControl;
};

class CGuiControl {
public:
    int m_nPosX;
    int m_nPosY;

    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual CGuiParentLink* GetParentLink() = 0;
};

class CGuiManager {
public:
    void SubtractControlHierarchyOffset(CGuiControl* pControl, int* pX, int* pY);
};

void CGuiManager::SubtractControlHierarchyOffset(CGuiControl* pControl, int* pX, int* pY) {
    if (pControl != 0) {
        if (pControl->GetParentLink() != 0) {
            CGuiParentLink* pLink = pControl->GetParentLink();
            SubtractControlHierarchyOffset(pLink->m_pParentControl, pX, pY);
        }
        *pX -= pControl->m_nPosX;
        *pY -= pControl->m_nPosY;
    }
}
