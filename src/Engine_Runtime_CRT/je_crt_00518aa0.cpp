// Function: je_crt_00518aa0
// Address:  0x00518aa0 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:02:58.246Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00518aa0
/*
 * Notes:
 * CGuiCompositeControl::SetChildrenHighlightState (Engine_Runtime_CRT.cpp, 0x00518AA0, 43B) forwards a 32-bit state parameter to up to two optional polymorphic child control pointers stored at offsets `+0x28` and `+0x2C`.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CGuiCompositeControl` instance (`__thiscall`, 1 stack argument, `ret 4`).
 *   - `+0x28`: `CGuiChildControl* m_pPrimaryChild` — first optional child control.
 *   - `+0x2C`: `CGuiChildControl* m_pSecondaryChild` — second optional child control.
 * - `nState` (`[esp+0xC]` after `push esi; push edi`, `int32_t`): state value forwarded to virtual method slot 15 (`[vtable+0x3C]`).
 * 
 * Algorithm & Side Effects:
 * 1. Checks `m_pPrimaryChild != NULL`; if present, calls `m_pPrimaryChild->SetHighlightState(nState)` via `[vtable+0x3C]`.
 * 2. Independently checks `m_pSecondaryChild != NULL`; if present, calls `m_pSecondaryChild->SetHighlightState(nState)` via `[vtable+0x3C]`.
 * 
 * Edge Cases & Codegen:
 * Both child pointers are safely null-checked independently, so either or both may be `NULL`. Because `m_pSecondaryChild` could theoretically be mutated by the first virtual call, MSVC 7.1 `/O2` reloads `[esi+0x2C]` after the first call, saving `this` in `esi` and `nState` in `edi`, and uses `eax` for the first vtable load and `edx` for the second.
 */

#include "je_common.h"

class CGuiChildControl {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void SetHighlightState(int32_t nState);
};

class CGuiCompositeControl {
public:
    uint8_t m_pad00[0x28];
    CGuiChildControl* m_pPrimaryChild;
    CGuiChildControl* m_pSecondaryChild;

    void SetChildrenHighlightState(int32_t nState);
};

void CGuiCompositeControl::SetChildrenHighlightState(int32_t nState) {
    if (m_pPrimaryChild != 0) {
        m_pPrimaryChild->SetHighlightState(nState);
    }
    if (m_pSecondaryChild != 0) {
        m_pSecondaryChild->SetHighlightState(nState);
    }
}
