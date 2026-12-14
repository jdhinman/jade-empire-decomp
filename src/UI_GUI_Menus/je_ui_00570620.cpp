// Function: je_ui_00570620
// Address:  0x00570620 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:03:51.968Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00570620
/*
 * Notes:
 * CGuiMenuHandler::OnMenuEvent handles a two-argument UI menu event callback, resetting panel 0x6B to mode 0 when the event tag matches either the integer sentinel `1` or the global menu reset tag address.
 * 
 * Parameters and key fields:
 * - Implicit `this` (`CGuiMenuHandler*`, passed in ECX): UI menu handler in `UI_GUI_Menus.cpp`.
 * - `this + 0x28` (`CGuiPanelManager* m_pPanelManager`): polymorphic panel manager whose vtable slot 0 (`+0x00`) is `virtual CGuiPanel* GetPanel(int nPanelId)`.
 * - `nControlId` (`int`, `[esp + 0x04]`): unused first callback parameter.
 * - `pEventTag` (`const void*`, `[esp + 0x08]`): event identifier or tag pointer compared against `1` and `&g_kMenuResetTag` (`0x0075b528`).
 * 
 * Algorithm and side effects:
 * 1. Loads `pEventTag` from `[esp + 0x08]` into `eax`.
 * 2. Compares `eax` against `1`; if equal, branches into the panel reset path. Otherwise compares `eax` against the immediate address `&g_kMenuResetTag` (`0x0075b528`); if unequal, returns immediately (`ret 0x8`).
 * 3. Loads `m_pPanelManager` from `[ecx + 0x28]` and its vtable pointer into `eax`.
 * 4. Pushes `0` (argument for `SetPanelMode`), pushes `0x6B` (107, panel ID), calls virtual slot 0 (`GetPanel(0x6B)`, which cleans `0x6B`), moves the returned `CGuiPanel*` into `ecx`, and calls `CGuiPanel::SetPanelMode(0)` (`0x005653b0`), which cleans `0`.
 * 5. Returns and cleans the 8 bytes of incoming stack parameters (`ret 0x8`).
 * 
 * Edge cases and invariants:
 * - No-op for all event tags other than `1` or `&g_kMenuResetTag`.
 * - Assumes both `m_pPanelManager` and the `CGuiPanel*` returned for ID `0x6B` are non-null when triggered.
 * 
 * Compiler codegen details:
 * - MSVC 7.1 `/O2` evaluates the outer call's argument (`push 0`) before the receiver expression's argument (`push 0x6B; call DWORD PTR [eax]`), relying on `__thiscall` callee stack cleanup of `GetPanel` to expose `0` at the top of the stack for `SetPanelMode` (37 bytes, 13 instructions, `stack_delta == 0`).
 */

#include "je_common.h"

class CGuiPanel {
public:
    void SetPanelMode(int nMode);
};

class CGuiPanelManager {
public:
    virtual CGuiPanel* GetPanel(int nPanelId);
};

extern int g_kMenuResetTag;

class CGuiMenuHandler {
public:
    uint8_t m_pad000[0x28];
    CGuiPanelManager* m_pPanelManager;

    void OnMenuEvent(int nControlId, const void* pEventTag);
};

void CGuiMenuHandler::OnMenuEvent(int nControlId, const void* pEventTag) {
    (void)nControlId;
    if (pEventTag == reinterpret_cast<const void*>(1) || pEventTag == &g_kMenuResetTag) {
        m_pPanelManager->GetPanel(0x6B)->SetPanelMode(0);
    }
}
