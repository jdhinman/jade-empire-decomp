// Function: je_ui_00548c90
// Address:  0x00548c90 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:02:26.318Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00548c90
/*
 * Notes:
 * CGuiMenuHandler::OnMenuSelection handles a two-argument UI menu callback, refreshing panel 0x62 when the second parameter falls outside `[-1, 0]` (i.e. `< -1`, `> 1`, or `> 0`).
 * 
 * Parameters and key fields:
 * - Implicit `this` (`CGuiMenuHandler*`, passed in ECX): UI menu event handler in `UI_GUI_Menus.cpp`.
 * - `this + 0x28` (`CGuiPanelManager* m_pPanelManager`): polymorphic panel manager whose vtable slot 0 (`+0x00`) is `virtual CGuiPanel* GetPanel(int nPanelId)`.
 * - `nControlId` (`int`, `[esp + 0x04]`): unused first callback argument.
 * - `nDelta` (`int`, `[esp + 0x08]`): signed integer state/delta code tested against `-1`, `1`, and `0`.
 * 
 * Algorithm and side effects:
 * 1. Loads `nDelta` from `[esp + 0x08]` into `eax`.
 * 2. Evaluates `nDelta < -1 || nDelta > 1 || nDelta > 0`: values `-1` and `0` skip directly to `ret 0x8`, while all other values proceed to refresh the panel.
 * 3. Loads `m_pPanelManager` from `[ecx + 0x28]`, pushes panel ID `0x62` (98), and calls virtual slot 0 (`GetPanel(0x62)`).
 * 4. Passes the returned `CGuiPanel*` in `ecx` to `CGuiPanel::RefreshPanel()` (`0x005613a0`), then returns and cleans 8 bytes of stack arguments (`ret 0x8`).
 * 
 * Edge cases and invariants:
 * - Both `m_pPanelManager` and the `CGuiPanel*` returned for ID `0x62` are assumed non-null whenever the branch is taken.
 * - No-op when `nDelta` is `-1` or `0`.
 * 
 * Compiler codegen details:
 * - MSVC 7.1 `/O2` emits the three short-circuit comparisons in exact source order (`cmp eax, -1; jl`, `cmp eax, 1; jg`, `test eax, eax; jle`) without collapsing the redundant `nDelta > 1` check, and cannot tail-call `RefreshPanel` (`ret`) because `OnMenuSelection` cleans 8 bytes (`ret 0x8`) (37 bytes, 14 instructions, `stack_delta == 0`).
 */

#include "je_common.h"

class CGuiPanel {
public:
    void RefreshPanel();
};

class CGuiPanelManager {
public:
    virtual CGuiPanel* GetPanel(int nPanelId);
};

class CGuiMenuHandler {
public:
    uint8_t m_pad000[0x28];
    CGuiPanelManager* m_pPanelManager;

    void OnMenuSelection(int nControlId, int nDelta);
};

void CGuiMenuHandler::OnMenuSelection(int nControlId, int nDelta) {
    (void)nControlId;
    if (nDelta < -1 || nDelta > 1 || nDelta > 0) {
        CGuiPanel* pPanel = m_pPanelManager->GetPanel(0x62);
        pPanel->RefreshPanel();
    }
}
