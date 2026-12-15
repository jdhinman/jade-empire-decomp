// Function: je_crt_0054d4d0
// Address:  0x0054d4d0 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:03:36.034Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054d4d0
/*
 * Notes:
 * Role & Subsystem:
 * CGuiPanelHandler::OnPanelEvent(void* pSender, CGuiEventTag* pEvent) (Engine_Runtime_CRT.cpp, VA 0x0054d4d0, 57 bytes) handles a GUI panel notification by clearing control 105 (0x69) and disabling control 10 (0xa) when the incoming event matches either sentinel value `1` or the global default event tag at `0x0075b528`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ECX`, `CGuiPanelHandler*`): GUI controller object.
 *   - `+0x28` (`m_pPanel`): Pointer to `CGuiPanel`, whose virtual slot 0 (`vtable[0]`) is `GetControlById(int32_t nControlId)`.
 * - `pSender` (`[esp+0x04]` on entry, unused): Event sender pointer.
 * - `pEvent` (`[esp+0x08]` on entry): Event tag/identifier checked against `1` and `&g_GuiDefaultEvent` (`0x0075b528`).
 * 
 * Algorithm & Side Effects:
 * If `pEvent == (CGuiEventTag*)1 || pEvent == &g_GuiDefaultEvent`, resolves control `105` (`0x69`) via `m_pPanel->GetControlById(105)` and calls `ClearSelection()` (`0x005613a0`), then resolves control `10` (`0xa`) via `m_pPanel->GetControlById(10)` and calls `SetEnabled(0)` (`0x005653b0`). Otherwise does nothing.
 * 
 * Compiler Codegen:
 * MSVC 7.1 pre-loads `pEvent` before saving `ESI`, evaluates the short-circuit `||` with `cmp eax, 1; je` / `cmp eax, <addr>; jne`, and pre-pushes the constant `0` argument for `SetEnabled(0)` before invoking virtual `GetControlById(10)`.
 */

#include "je_common.h"

struct CGuiEventTag {
    int32_t m_nId;
};

extern CGuiEventTag g_GuiDefaultEvent;

struct CGuiControl {
    void ClearSelection();
    void SetEnabled(int32_t bEnabled);
};

struct CGuiPanel {
    virtual CGuiControl* GetControlById(int32_t nControlId) = 0;
};

class CGuiPanelHandler {
public:
    unsigned char m_pad00[0x28];
    CGuiPanel* m_pPanel;

    void OnPanelEvent(void* pSender, CGuiEventTag* pEvent);
};

void CGuiPanelHandler::OnPanelEvent(void* pSender, CGuiEventTag* pEvent) {
    if (pEvent == (CGuiEventTag*)1 || pEvent == &g_GuiDefaultEvent) {
        m_pPanel->GetControlById(105)->ClearSelection();
        m_pPanel->GetControlById(10)->SetEnabled(0);
    }
}
