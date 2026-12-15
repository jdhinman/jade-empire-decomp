// Function: je_crt_0058bf60
// Address:  0x0058bf60 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:59:04.844Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058bf60
/*
 * Notes:
 * Role & Subsystem:
 * `CGuiPanel::OnControlEvent` (`Engine_Runtime_CRT.cpp`) handles a UI control/input notification on a GUI panel, gating transition to GUI panel `0x64` (100) behind fade-in completion, trigger-control identity, and active panel state.
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `__thiscall`): pointer to `CGuiPanel`:
 *   - `+0x028`: `m_pOwner` (`CGuiOwner*`), interface whose vtable slot `0` (`GetGuiManager()`) returns the `CGuiManager*`.
 *   - `+0x0D4`: `m_nState` (`int`), panel state checked for equality with `1`.
 *   - `+0xFA4`: `m_fFadeProgress` (`float`), transition/fade progress compared against `1.0f`.
 * - `nEventType` (`[esp+0x4]`, `int`): unused in this handler.
 * - `pControl` (`[esp+0x8]`, `void*`): control handle/identifier checked against `(void*)1` or `&g_PrimaryTriggerControl` (callee-cleaned `ret 0x8`).
 * 
 * Algorithm & Side Effects:
 * Returns immediately if `m_fFadeProgress < 1.0f`. Otherwise checks whether `pControl` matches `(void*)1` or `&g_PrimaryTriggerControl` and `m_nState == 1`. When all conditions hold, calls `m_pOwner->GetGuiManager()->OpenPanel(0x64, 0)` to open panel `0x64` non-modally.
 * 
 * Edge Cases & Codegen Notes:
 * Using `if (m_fFadeProgress < 1.0f) return;` causes MSVC 7.1 to emit `fld; fcomp 1.0f; fnstsw ax; test ah, 0x5; jnp` (branching only when strictly less than `1.0f`, not NaN). Arguments `(0x64, 0)` are pushed before evaluating the virtual `GetGuiManager()` call, matching all 20 instructions with zero stack frame.
 */

#include "je_common.h"

struct CGuiManager {
    void OpenPanel(int nPanelId, int bModal);
};

struct CGuiOwner {
    virtual CGuiManager* GetGuiManager() = 0;
};

struct CGuiControl {
    int m_nControlId;
};

extern CGuiControl g_PrimaryTriggerControl;

struct CGuiPanel {
    uint8_t m_pad00[0x28];
    CGuiOwner* m_pOwner;
    uint8_t m_pad2C[0xA8];
    int m_nState;
    uint8_t m_padD8[0xECC];
    float m_fFadeProgress;

    void OnControlEvent(int nEventType, void* pControl);
};

void CGuiPanel::OnControlEvent(int nEventType, void* pControl) {
    (void)nEventType;
    if (m_fFadeProgress < 1.0f) {
        return;
    }
    if (pControl == (void*)1 || pControl == &g_PrimaryTriggerControl) {
        if (m_nState == 1) {
            m_pOwner->GetGuiManager()->OpenPanel(0x64, 0);
        }
    }
}
