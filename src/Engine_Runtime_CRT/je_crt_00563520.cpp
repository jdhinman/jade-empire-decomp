// Function: je_crt_00563520
// Address:  0x00563520 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:38:13.565Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00563520
/*
 * Notes:
 * Role & Subsystem:
 * UI panel scroll-step handler in Engine_Runtime_CRT.cpp (VA 0x00563520, 46 bytes). Processes negative directional scroll input for an interactive list panel, updating the active selection and resetting the key-repeat delay timer.
 * 
 * Parameters & Struct Layout:
 * Uses `__thiscall` with `this` (`CGuiPanelScrollHandler*`) in `ECX` and two stack arguments (`ret 0x8`): `CGuiControl* pControl` (`[esp+0x4]`) and `int nDirection` (`[esp+0x8]`). At offset `+0x460C`, the panel stores `float m_fScrollRepeatDelay`.
 * 
 * Algorithm & Side Effects:
 * First checks whether `nDirection == -1`. If so, it queries `pControl` via virtual slot 18 (`vtable + 0x48`, `GetControlState()`). When that virtual call returns `0`, the handler invokes `AdjustListSelection(-1)` (VA `0x0055F7D0`, which decrements the panel's active list index with a zero floor) and stores `0.3f` (`0x3E99999A`) into `m_fScrollRepeatDelay` (`[this+0x460C]`).
 * 
 * Edge Cases & Invariants:
 * Any `nDirection != -1` or non-zero control state exits immediately without modifying selection or the repeat timer. `pControl` is assumed non-null whenever `nDirection == -1`.
 * 
 * Compiler Codegen:
 * MSVC .NET 2003 (`/O2 /Oy`) schedules the initial `cmp DWORD PTR [esp+0x8], -1` before saving `ESI`, checks `test eax, eax` after the indirect `call DWORD PTR [eax+0x48]`, and writes the IEEE-754 float `0.3f` directly as an immediate `mov DWORD PTR [esi+0x460C], 0x3e99999a` with `stack_delta = 0`.
 */

#include "je_common.h"

class CGuiControl {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual int GetControlState() = 0;
};

class CGuiPanelScrollHandler {
public:
    unsigned char m_pad00[0x460C];
    float m_fScrollRepeatDelay;

    void AdjustListSelection(int nDelta);
    void HandleScrollStep(CGuiControl* pControl, int nDirection);
};

void CGuiPanelScrollHandler::HandleScrollStep(CGuiControl* pControl, int nDirection)
{
    if (nDirection == -1 && pControl->GetControlState() == 0)
    {
        AdjustListSelection(-1);
        m_fScrollRepeatDelay = 0.3f;
    }
}
