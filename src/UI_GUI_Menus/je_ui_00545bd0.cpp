// Function: je_ui_00545bd0
// Address:  0x00545bd0 (58 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:09:35.383Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00545bd0
/*
 * Notes:
 * CGuiMenuPanel::OnMenuEvent is a GUI menu callback in UI_GUI_Menus.cpp that reacts to a specific event notification when the menu panel is in one of its two active display modes.
 * 
 * Signature & Layout:
 * - Calling convention: __thiscall (`this` in ECX, 2 stack parameters `int nControlId, int nEventType`, callee cleans 8 bytes via `ret 0x8`). `nControlId` is unused by this handler.
 * - `CGuiMenuPanel`: stores its current mode state `m_nMenuMode` at offset `+0x6778`.
 * - `g_pClientExoApp`: global client application singleton holding a subsystem pointer `m_pGuiSubSystem` at offset `+0xB4`.
 * 
 * Algorithm & Side Effects:
 * 1. Checks `nEventType == 1` directly from `[esp+0x8]` before branching; if not equal, immediately returns.
 * 2. Loads `m_nMenuMode` (`[esi+0x6778]`) and verifies `m_nMenuMode == 1 || m_nMenuMode == 0`; otherwise returns with no side effects.
 * 3. Calls `g_pClientExoApp->m_pGuiSubSystem->SetState(1)` to update the client GUI subsystem state.
 * 4. Calls `this->RefreshMenu(0, 0)` to refresh or reset the menu panel state.
 * 
 * Edge Cases & Codegen:
 * - Assumes `g_pClientExoApp` and `g_pClientExoApp->m_pGuiSubSystem` are non-null when the menu event fires.
 * - MSVC 7.1 `/O2` evaluates `cmp DWORD PTR [esp+0x8], 1` ahead of `push esi; mov esi, ecx` and tests `m_nMenuMode == 1` (`cmp eax, 1; je`) before `m_nMenuMode == 0` (`test eax, eax; jne`), matching the exact branch layout.
 */

#include "je_common.h"

struct CGuiSubSystem {
    void SetState(int nState);
};

struct CClientExoApp {
    uint8_t m_pad00[0xb4];
    CGuiSubSystem* m_pGuiSubSystem;
};

extern CClientExoApp* g_pClientExoApp;

struct CGuiMenuPanel {
    uint8_t m_pad00[0x6778];
    int m_nMenuMode;

    void RefreshMenu(int nParam1, int nParam2);
    void OnMenuEvent(int nControlId, int nEventType);
};

void CGuiMenuPanel::OnMenuEvent(int nControlId, int nEventType) {
    if (nEventType == 1) {
        if (m_nMenuMode == 1 || m_nMenuMode == 0) {
            g_pClientExoApp->m_pGuiSubSystem->SetState(1);
            RefreshMenu(0, 0);
        }
    }
}
