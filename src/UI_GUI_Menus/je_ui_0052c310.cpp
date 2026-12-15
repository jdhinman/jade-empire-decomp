// Function: je_ui_0052c310
// Address:  0x0052c310 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:13:08.460Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0052c310
/*
 * Notes:
 * CGuiInGameLoop::SyncActiveSubPanel (VA 0x0052c310, 67 B, originally from cguiingameloop.cpp) reconciles the currently active in-game menu sub-panel index with the panel requested on the CGuiInGameLoop instance.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX, `__thiscall`, no stack arguments): `CGuiInGameLoop*` instance.
 * - `this+0xd4` (`m_nRequestedPanel`): `int` target sub-panel index (valid range 0..8, as asserted in the callees).
 * - `g_pClientExoApp` (global `0x76c924`) -> `+0xb4` (`m_pPanelManager`): `CGuiPanelManager*` queried via `GetPanelByIndex(0x2c)` (VA `0x55d9f0`, which guards against sentinel index `0x6d` and indexes `[ecx+0x8c]`).
 * - `g_nActiveInGamePanel` (global `0x76cbd8`): `int` tracking the currently open sub-panel index.
 * 
 * Algorithm & Side Effects:
 * 1. Queries `g_pClientExoApp->m_pPanelManager->GetPanelByIndex(0x2c)`. If the parent in-game loop panel (index 44) is not active/present (`NULL`), the function returns immediately without modifying state.
 * 2. Loads `m_nRequestedPanel` from `[this+0xd4]` and compares it with `g_nActiveInGamePanel`.
 * 3. If they differ, calls `CloseSubPanel(g_nActiveInGamePanel)` (VA `0x52be60`, asserts `0 <= idx < 9`), updates `g_nActiveInGamePanel` to the requested index, and transitions to the new panel via a sibling tail call (`jmp`) to `OpenActiveSubPanel()` (VA `0x52b990`, asserts `0 <= g_nActiveInGamePanel < 9`).
 * 
 * Codegen Notes:
 * MSVC 7.1 `/O2 /Oy` caches `this` in `esi`, delays saving `edi` until after the panel-presence check, holds `m_nRequestedPanel` in `edi` across `CloseSubPanel`, and emits a tail `jmp` after restoring `edi` and `esi`.
 */

#include "je_common.h"

class CGuiPanel;

class CGuiPanelManager {
public:
    CGuiPanel* GetPanelByIndex(int nPanelIndex);
};

class CClientExoApp {
public:
    unsigned char m_pad00[0xb4];
    CGuiPanelManager* m_pPanelManager;
};

extern CClientExoApp* g_pClientExoApp;
extern int g_nActiveInGamePanel;

class CGuiInGameLoop {
public:
    unsigned char m_pad00[0xd4];
    int m_nRequestedPanel;

    void CloseSubPanel(int nPanelIndex);
    void OpenActiveSubPanel();
    void SyncActiveSubPanel();
};

void CGuiInGameLoop::SyncActiveSubPanel() {
    if (g_pClientExoApp->m_pPanelManager->GetPanelByIndex(0x2c) != 0) {
        int nRequested = m_nRequestedPanel;
        if (nRequested != g_nActiveInGamePanel) {
            CloseSubPanel(g_nActiveInGamePanel);
            g_nActiveInGamePanel = nRequested;
            OpenActiveSubPanel();
        }
    }
}
