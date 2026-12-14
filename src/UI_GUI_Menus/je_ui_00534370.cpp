// Function: je_ui_00534370
// Address:  0x00534370 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:17:30.404Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00534370
/*
 * Notes:
 * Role & Subsystem:
 * CGuiAmuletPanel::OnStatsButtonEvent (VA 0x00534370, 51 bytes, UI_GUI_Menus.cpp) is a GUI button event callback registered on the Amulet/Gems menu panel (control at offset +0x3514 on the panel object, alongside adjacent button controls at +0x3250 and +0x37D8). During panel initialization (around VA 0x005376E2), it is bound to both event ID 0x05 (standard pointer/click activation) and event ID 0x29 (gamepad/keyboard confirm activation).
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX, unused): CGuiAmuletPanel instance.
 * - `nEventId` ([esp+4], unused): GUI event identifier passed by the control dispatcher.
 * - `pEventData` ([esp+8]): Event payload/source pointer checked against sentinel value `(void*)1` or the address of the global GUI confirmation event source (`g_GuiConfirmSource`, VA 0x0075B528).
 * - `g_pAppManager` (VA 0x0076C924): Global application manager pointer; offset `+0xB4` holds `CGuiManager* m_pGuiManager`.
 * 
 * Algorithm & Side Effects:
 * If `pEventData` equals sentinel `1` or `&g_GuiConfirmSource`, the handler invokes `g_pAppManager->m_pGuiManager->OpenPanel(0x3B, 0)` (VA 0x005653B0) to open/activate GUI panel ID 59 (`0x3B`, the companion stats/character-sheet overlay from the Amulet screen) with force flag `0`. Otherwise it returns immediately without side effects.
 * 
 * Compiler Codegen:
 * Because both `OnStatsButtonEvent` and `CGuiManager::OpenPanel` are `__thiscall` methods taking two 32-bit stack arguments (`ret 0x8`) and returning `void`, MSVC .NET 2003 (`/O2`) applies sibling tail-call optimization: it loads `g_pAppManager->m_pGuiManager` into `ecx`, overwrites the incoming stack arguments `[esp+8] = 0` and `[esp+4] = 0x3B` in place, and jumps directly to `CGuiManager::OpenPanel`.
 */

#include "je_common.h"

class CGuiManager {
public:
    void OpenPanel(int nPanelId, int bForce);
};

struct CAppManager {
    unsigned char m_pad00[0xB4];
    CGuiManager* m_pGuiManager;
};

struct CGuiEventSource {
    int m_nState;
};

extern CAppManager* g_pAppManager;
extern CGuiEventSource g_GuiConfirmSource;

class CGuiAmuletPanel {
public:
    void OnStatsButtonEvent(unsigned int nEventId, void* pEventData);
};

void CGuiAmuletPanel::OnStatsButtonEvent(unsigned int nEventId, void* pEventData) {
    (void)nEventId;
    if (pEventData == reinterpret_cast<void*>(1) || pEventData == &g_GuiConfirmSource) {
        g_pAppManager->m_pGuiManager->OpenPanel(0x3B, 0);
    }
}
