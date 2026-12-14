// Function: je_ui_005705f0
// Address:  0x005705f0 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:03:27.897Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005705f0
/*
 * Notes:
 * Role & Subsystem:
 * `CGuiDialogButton::OnDialogButtonEvent` (VA 0x005705f0, 37 bytes) in `UI_GUI_Menus.cpp`. GUI button/control event handler (sibling to `0x0055cf80`) that filters the incoming event token (`pEventParam`) against two activation/cancel tokens (`1` and the global event sentinel at `0x0075b528`), and when matched, triggers a screen transition (`0x5b`, `0`) via the host panel's screen manager (`je_crt_005653b0`).
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, `CGuiDialogButton*`): GUI control instance; offset `+0x28` holds `CGuiPanelHost* m_pHost`.
 * - `nEventType` (`[esp+0x4]`, `uint32_t`): Unused first callback argument.
 * - `pEventParam` (`[esp+0x8]`, `void*`): Event token compared against `(void*)1` and `&g_GuiCancelEventToken` (`0x0075b528`).
 * - `CGuiPanelHost` vtable slot 0 (`+0x00`, `GetScreenManager()`): Returns `CGuiScreenManager*`.
 * 
 * Algorithm & Side Effects:
 * - Checks `pEventParam == (void*)1 || pEventParam == &g_GuiCancelEventToken`.
 * - If neither matches, returns immediately (`ret 0x8`).
 * - If either matches, fetches `CGuiScreenManager*` via `m_pHost->GetScreenManager()` (vtable slot 0) and calls `TransitionToScreen(0x5b, 0)` (`0x005653b0`, `__thiscall`, callee cleans 8 bytes).
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope` (`__thiscall`, callee cleans 8 bytes).
 * - Pushing the two immediate arguments (`0` and `0x5b`) before invoking `m_pHost->GetScreenManager()`, then moving `eax` into `ecx` for the direct call to `0x005653b0`, matches all 13 instructions identically.
 */

#include "je_common.h"

class CGuiScreenManager {
public:
    void TransitionToScreen(uint32_t nScreenId, uint32_t nFlags);
};

class CGuiPanelHost {
public:
    virtual CGuiScreenManager* GetScreenManager();
};

extern uint32_t g_GuiCancelEventToken;

class CGuiDialogButton {
public:
    uint8_t m_pad00[0x28];
    CGuiPanelHost* m_pHost;

    void OnDialogButtonEvent(uint32_t nEventType, void* pEventParam);
};

void CGuiDialogButton::OnDialogButtonEvent(uint32_t nEventType, void* pEventParam) {
    if (pEventParam == (void*)1 || pEventParam == &g_GuiCancelEventToken) {
        m_pHost->GetScreenManager()->TransitionToScreen(0x5b, 0);
    }
}
