// Function: je_crt_0054d990
// Address:  0x0054d990 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:03:17.359Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054d990
/*
 * Notes:
 * CGuiPanel::OnControlEvent (VA 0x0054D990, 57 bytes, Engine_Runtime_CRT.cpp) is a GUI panel event callback that filters incoming control events for two specific event tokens (sentinel `1` or `&g_CancelEventToken` at VA 0x0075B528), restores UI input state on the global GUI manager, and delegates to the panel's action handler.
 * 
 * Parameters & Globals:
 * - `this` (`CGuiPanel*`, ECX): Active GUI panel receiving the control event.
 * - `pSender` (`void*`, `[esp+4]`): Control/widget originating the event.
 * - `pEvent` (`CGuiEventToken*`, `[esp+8]`): Event token pointer compared against sentinel `1` and `&g_CancelEventToken`.
 * - `g_pGuiManager` (VA 0x0076C924): Global GUI manager singleton containing `CGuiInputController* m_pInputController` at `+0xB4`.
 * 
 * Algorithm & Side Effects:
 * 1. Tests `pEvent == (CGuiEventToken*)1 || pEvent == &g_CancelEventToken`. If neither matches, returns immediately without side effects (`ret 0x8`).
 * 2. Calls `g_pGuiManager->m_pInputController->SetInputEnabled(1)` (VA 0x0051BF00) to re-enable or update the GUI input controller state.
 * 3. Calls `this->HandleAction(pSender, pEvent)` (VA 0x0054D570) to process the panel action.
 * 
 * Codegen Notes:
 * MSVC 7.1 `/O2` saves `pEvent` in `esi` and `this` in `edi`, short-circuits the `||` test with `cmp esi, 1; je` followed by `cmp esi, <addr>; jne`, and defers loading `pSender` (`[esp+0xC]`) until after `SetInputEnabled(1)` returns.
 */

#include "je_common.h"

struct CGuiEventToken {
    uint32_t m_nTag;
};

extern CGuiEventToken g_CancelEventToken;

class CGuiInputController {
public:
    void SetInputEnabled(int32_t bEnabled);
};

struct CGuiManager {
    uint8_t m_pad00[0xB4];
    CGuiInputController* m_pInputController;
};

extern CGuiManager* g_pGuiManager;

class CGuiPanel {
public:
    void HandleAction(void* pSender, CGuiEventToken* pEvent);
    void OnControlEvent(void* pSender, CGuiEventToken* pEvent);
};

void CGuiPanel::OnControlEvent(void* pSender, CGuiEventToken* pEvent) {
    if (pEvent == (CGuiEventToken*)1 || pEvent == &g_CancelEventToken) {
        g_pGuiManager->m_pInputController->SetInputEnabled(1);
        HandleAction(pSender, pEvent);
    }
}
