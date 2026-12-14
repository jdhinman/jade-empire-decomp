// Function: je_crt_0055cf80
// Address:  0x0055cf80 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:02:27.736Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055cf80
/*
 * Notes:
 * Role & Subsystem:
 * `CGuiMenuButton::OnButtonEvent` (VA 0x0055cf80, 37 bytes) in `Engine_Runtime_CRT.cpp`. GUI button/control event handler that filters the incoming event token (`pEventParam`) against two recognized activation/cancel tokens (`1` and the global event sentinel at `0x0075b528`), and when matched, triggers a screen transition (`0x62`, `0`) via the host panel's screen manager (`je_crt_005653b0`).
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, `CGuiMenuButton*`): GUI control instance; offset `+0x28` holds `CGuiPanelHost* m_pHost`.
 * - `nEventType` (`[esp+0x4]`, `uint32_t`): Unused first callback argument.
 * - `pEventParam` (`[esp+0x8]`, `void*`): Event payload/token compared against `(void*)1` and `&g_GuiCancelEventToken` (`0x0075b528`).
 * - `CGuiPanelHost` vtable slot 0 (`+0x00`, `GetScreenManager()`): Returns `CGuiScreenManager*`.
 * 
 * Algorithm & Side Effects:
 * - Checks `pEventParam == (void*)1 || pEventParam == &g_GuiCancelEventToken`.
 * - If neither matches, returns immediately (`ret 0x8`).
 * - If either matches, fetches `CGuiScreenManager*` via `m_pHost->GetScreenManager()` (vtable slot 0) and calls `TransitionToScreen(0x62, 0)` (`0x005653b0`, `__thiscall`, callee cleans 8 bytes).
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope` (`__thiscall`, callee cleans 8 bytes).
 * - Because `TransitionToScreen(0x62, 0)` takes two immediate stack arguments, MSVC 7.1 pushes `0` and `0x62` before invoking `m_pHost->GetScreenManager()`, then moves the returned pointer from `eax` into `ecx` before the direct call to `0x005653b0`.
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

class CGuiMenuButton {
public:
    uint8_t m_pad00[0x28];
    CGuiPanelHost* m_pHost;

    void OnButtonEvent(uint32_t nEventType, void* pEventParam);
};

void CGuiMenuButton::OnButtonEvent(uint32_t nEventType, void* pEventParam) {
    if (pEventParam == (void*)1 || pEventParam == &g_GuiCancelEventToken) {
        m_pHost->GetScreenManager()->TransitionToScreen(0x62, 0);
    }
}
