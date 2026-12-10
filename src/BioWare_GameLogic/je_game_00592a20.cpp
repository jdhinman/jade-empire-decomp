// Function: je_game_00592a20
// Address:  0x00592a20 (105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:36:48.159Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00592a20
/*
 * Notes:
 * CGuiSubPanel::OnControlEvent (VA 0x00592a20, 105 bytes, BioWare_GameLogic.cpp) filters incoming GUI control notifications for confirmation/cancel/special event tokens, clears a pending state flag, and dispatches handling for the active control.
 * 
 * Parameters & Layout:
 * - `this` (ECX, preserved in ESI): `CGuiSubPanel` (`m_pActiveControl` at +0x2C, `m_nFlags` byte at +0x49, embedded control subobject `m_embeddedControl` at +0xD00).
 * - `pControl` (stack +0x04, EDI): Source GUI control pointer.
 * - `nEventType` (stack +0x08, EBX): Event code or tag address (`1`, `3`, or `&g_nSpecialGuiEventTag` at 0x75b528).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if `nEventType` is not `1`, `3`, or `(int)&g_nSpecialGuiEventTag`.
 * 2. Clears bit 2 (`0x04`) of `m_nFlags` (+0x49).
 * 3. If `m_pActiveControl == pControl`:
 *    - If `pControl == &m_embeddedControl` (+0xD00), calls `HandleEmbeddedEvent(pControl, nEventType)` (0x591ce0) and `RefreshFocus()` (0x5918f0).
 *    - Otherwise checks `CanHandleControlEvent()` (0x591790); if true, calls `HandleControlEvent(pControl, nEventType)` (0x592590), then calls `RefreshFocus()` (0x5918f0).
 * 
 * Modding & Codegen Notes:
 * Hooking this handler lets UI mods intercept confirmation/cancel actions on sub-panel controls. MSVC 7.1 tail-duplicates the `RefreshFocus()` + epilogue path on the embedded-control branch.
 */

#include "je_common.h"

extern char g_nSpecialGuiEventTag;

class CGuiSubPanel {
public:
    unsigned char m_pad00[0x2C];
    void* m_pActiveControl;
    unsigned char m_pad30[0x19];
    unsigned char m_nFlags;
    unsigned char m_pad4A[0xCB6];
    int m_embeddedControl;

    void HandleEmbeddedEvent(void* pControl, int nEventType);
    void RefreshFocus();
    int CanHandleControlEvent();
    void HandleControlEvent(void* pControl, int nEventType);

    void OnControlEvent(void* pControl, int nEventType);
};

void CGuiSubPanel::OnControlEvent(void* pControl, int nEventType) {
    if (nEventType != 1 && nEventType != 3 && nEventType != (int)&g_nSpecialGuiEventTag) {
        return;
    }
    m_nFlags &= ~0x04;
    if (m_pActiveControl == pControl) {
        if (m_pActiveControl == (void*)&m_embeddedControl) {
            HandleEmbeddedEvent(pControl, nEventType);
            RefreshFocus();
        } else {
            if (CanHandleControlEvent()) {
                HandleControlEvent(pControl, nEventType);
            }
            RefreshFocus();
        }
    }
}
