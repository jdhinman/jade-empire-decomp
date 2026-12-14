// Function: je_crt_00583810
// Address:  0x00583810 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:10:12.044Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00583810
/*
 * Notes:
 * Subsystem & Role:
 * `CGuiDialogScreen::OnChildControlEvent` (`Engine_Runtime_CRT.cpp`, VA `0x00583810`, 50 bytes) is a `__thiscall` child-control event handler on a GUI dialog/screen class (size > `0x4008`) that filters out events originating from two specific embedded child controls and forwards all other events to a third embedded control's virtual event handler.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CGuiDialogScreen*` containing three contiguous embedded `CGuiControl` subobjects of stride `0x54C` bytes:
 *   - `+0x0BEC`: `CGuiControl m_primaryControl`
 *   - `+0x1138`: `CGuiControl m_secondaryControl`
 *   - `+0x1684`: `CGuiControl m_fallbackControl` (vtable slot 6 at `+0x18`: `virtual void HandleControlEvent(int nEventId, int nParam)`)
 * - `CGuiControl* pControl` (`[esp+0x4]`): pointer to the control that raised the event.
 * - `int nParam` (`[esp+0x8]`): secondary event parameter forwarded unchanged on the tail call.
 * 
 * Algorithm & Side Effects:
 * 1. Compares `pControl` against `&m_primaryControl` (`this + 0xBEC`) and `&m_secondaryControl` (`this + 0x1138`).
 * 2. If `pControl` matches either embedded control, returns immediately (`ret 0x8`) with no side effects.
 * 3. Otherwise adjusts `this` (`ecx += 0x1684`) to `&m_fallbackControl`, overwrites `[esp+0x4]` with `0x2F` (47), and tail-calls `m_fallbackControl`'s virtual slot `+0x18` (`jmp DWORD PTR [eax+0x18]`).
 * 
 * Compiler Codegen:
 * Dispatching via a `CGuiControl*` pointer prevents MSVC 7.1 static devirtualization of the embedded member and lets `/O2` perform sibling tail-call optimization, reusing the caller's 8-byte argument frame by overwriting `[esp+0x4]` with `0x2F` and jumping directly through `[vtable+0x18]`.
 */

#include "je_common.h"

class CGuiControl {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void HandleControlEvent(int nEventId, int nParam);

    uint8_t m_pad04[0x548];
};

class CGuiDialogScreen {
public:
    uint8_t m_pad00[0xBEC];
    CGuiControl m_primaryControl;    // +0x0BEC
    CGuiControl m_secondaryControl;  // +0x1138
    CGuiControl m_fallbackControl;   // +0x1684

    void OnChildControlEvent(CGuiControl* pControl, int nParam);
};

void CGuiDialogScreen::OnChildControlEvent(CGuiControl* pControl, int nParam) {
    if (pControl != &m_primaryControl && pControl != &m_secondaryControl) {
        CGuiControl* pFallback = &m_fallbackControl;
        pFallback->HandleControlEvent(0x2F, nParam);
    }
}
