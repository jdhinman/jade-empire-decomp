// Function: je_crt_005833f0
// Address:  0x005833f0 (71 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:58:22.380Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005833f0
/*
 * Notes:
 * Event handler callback on a dual-control GUI panel (`CGuiDualListPanel::OnToggleFocusEvent`) registered for GUI event ID `0x19` (25) via the panel's event registration method.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): pointer to `CGuiDualListPanel`.
 *   - `+0x002c` (`m_pFocusedControl`): pointer to the currently focused/active `CGuiChildControl*`.
 *   - `+0x0bec` (`m_primaryControl`): first embedded `CGuiChildControl` (size `0x54c`), with vtable at `+0x00` and state flags byte `m_nFlags` at `+0x38` (panel offset `+0x0c24`).
 *   - `+0x1138` (`m_secondaryControl`): second embedded `CGuiChildControl` (size `0x54c`), with `m_nFlags` at `+0x38` (panel offset `+0x1170`).
 * - `nEventId` (`[esp+0x4]`): incoming event identifier (overwritten with `0x19` on tail dispatch).
 * - `pEventData` (`[esp+0x8]`): opaque event payload forwarded unmodified to the target child control.
 * 
 * Algorithm & Side Effects:
 * - Tests whether `m_primaryControl` has flag bit `0x2` (enabled/visible) set and is not already `m_pFocusedControl`. If so, forwards event `0x19` with `pEventData` via virtual slot 6 (`vtable + 0x18`, `ProcessEvent`) and returns immediately.
 * - Otherwise performs the same check against `m_secondaryControl` and forwards event `0x19` if eligible.
 * - If neither child control is eligible (both disabled or the only enabled one is already focused), returns with no side effects.
 * 
 * Codegen Details:
 * - MSVC 7.1 `/O2` hoists the constant `0x2` into `dl` across both flag tests, uses `lea` to compute each embedded subobject address for both the pointer inequality check and `this` setup, and performs sibling tail-call optimization by overwriting `[esp+0x4]` with `0x19` and executing `jmp DWORD PTR [eax+0x18]`.
 */

#include "je_common.h"

class CGuiChildControl {
public:
    virtual void Slot0() {}
    virtual void Slot1() {}
    virtual void Slot2() {}
    virtual void Slot3() {}
    virtual void Slot4() {}
    virtual void Slot5() {}
    virtual void ProcessEvent(int nEventId, void* pEventData) {}

    unsigned char m_pad04[0x34];
    unsigned char m_nFlags;       // +0x38
    unsigned char m_pad39[0x513]; // total size 0x54c
};

class CGuiDualListPanel {
public:
    unsigned char m_pad00[0x2c];
    CGuiChildControl* m_pFocusedControl; // +0x2c
    unsigned char m_pad30[0xbbc];
    CGuiChildControl m_primaryControl;   // +0xbec (flags at +0xc24)
    CGuiChildControl m_secondaryControl; // +0x1138 (flags at +0x1170)

    void OnToggleFocusEvent(int nEventId, void* pEventData);
};

void CGuiDualListPanel::OnToggleFocusEvent(int nEventId, void* pEventData) {
    if ((m_primaryControl.m_nFlags & 0x2) && m_pFocusedControl != &m_primaryControl) {
        m_primaryControl.ProcessEvent(0x19, pEventData);
    } else if ((m_secondaryControl.m_nFlags & 0x2) && m_pFocusedControl != &m_secondaryControl) {
        m_secondaryControl.ProcessEvent(0x19, pEventData);
    }
}
