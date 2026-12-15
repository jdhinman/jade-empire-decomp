// Function: je_crt_00531f70
// Address:  0x00531f70 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:22:56.950Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00531f70
/*
 * Notes:
 * GUI option activation handler (`CGuiOptionControl::OnOptionActivated`) that applies the control's selected value to the global GUI manager and dismisses any active modal control when triggered with a positive event code.
 * 
 * Signature & ABI (`__thiscall`, `this` in ECX, callee cleans 8 bytes via `ret 0x8`):
 * - `nControlId` (`[esp+0x4]`): originating GUI control identifier (unused).
 * - `nEventCode` (`[esp+0x8]`): signed event code; returns immediately when `nEventCode <= 0`.
 * 
 * Struct layout & algorithm:
 * - Loads `g_pAppManager->m_pGuiManager` (`0x0076c924`, `+0xb4`) into a local pointer `pGui` (`esi`).
 * - Calls virtual slot 25 (`[vtable+0x64]`, `GetSelectedValue`) on `this` and passes the returned value to `pGui->ApplySelection(...)` (`0x005613a0`).
 * - Reloads `g_pAppManager->m_pGuiManager` and inspects `m_pModalControl` at `+0x60`. If non-null, calls virtual slot 17 (`[vtable+0x44]`, `SetVisible(0)`) on the modal control and clears `m_pModalControl` to `NULL`.
 * 
 * Codegen note: binding `CGuiManager* pGui = g_pAppManager->m_pGuiManager;` before calling `GetSelectedValue()` makes MSVC 7.1 hoist the `m_pGuiManager` load into `esi` ahead of the virtual call and aligns `eax`/`edx` scratch register allocation across both halves.
 */

#include "je_common.h"

class CGuiModalControl {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc01() = 0;
    virtual void VFunc02() = 0;
    virtual void VFunc03() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc05() = 0;
    virtual void VFunc06() = 0;
    virtual void VFunc07() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc09() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc11() = 0;
    virtual void VFunc12() = 0;
    virtual void VFunc13() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc15() = 0;
    virtual void VFunc16() = 0;
    virtual void SetVisible(int32_t bVisible) = 0;
};

class CGuiManager {
public:
    uint8_t m_pad00[0x60];
    CGuiModalControl* m_pModalControl;

    void ApplySelection(int32_t nValue);
    void DismissModalControl() {
        if (m_pModalControl) {
            m_pModalControl->SetVisible(0);
            m_pModalControl = 0;
        }
    }
};

class CAppManager {
public:
    uint8_t m_pad00[0xb4];
    CGuiManager* m_pGuiManager;
};

extern CAppManager* g_pAppManager;

class CGuiOptionControl {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc01() = 0;
    virtual void VFunc02() = 0;
    virtual void VFunc03() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc05() = 0;
    virtual void VFunc06() = 0;
    virtual void VFunc07() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc09() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc11() = 0;
    virtual void VFunc12() = 0;
    virtual void VFunc13() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc15() = 0;
    virtual void VFunc16() = 0;
    virtual void VFunc17() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc19() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc21() = 0;
    virtual void VFunc22() = 0;
    virtual void VFunc23() = 0;
    virtual void VFunc24() = 0;
    virtual int32_t GetSelectedValue() = 0;

    void OnOptionActivated(int32_t nControlId, int32_t nEventCode);
};

void CGuiOptionControl::OnOptionActivated(int32_t nControlId, int32_t nEventCode) {
    if (nEventCode > 0) {
        CGuiManager* pGui = g_pAppManager->m_pGuiManager;
        pGui->ApplySelection(GetSelectedValue());
        g_pAppManager->m_pGuiManager->DismissModalControl();
    }
}
