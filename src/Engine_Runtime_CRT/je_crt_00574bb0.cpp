// Function: je_crt_00574bb0
// Address:  0x00574bb0 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:49:16.468Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00574bb0
/*
 * Notes:
 * Subsystem / Role:
 * UI screen event handler (`CUIScreenHandler::OnActionConfirmed`) in `Engine_Runtime_CRT.cpp` / UI screen dispatch layer. Filters incoming control/event notifications for either the standard confirm code (`1`) or the global confirm-event token (`g_ConfirmEventToken`), resets the active panel control's highlight/selection index to `0`, and forwards the notification to the handler's confirm dispatcher.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ECX`, `__thiscall`): pointer to `CUIScreenHandler` instance:
 *   - `+0x28`: `CUIPanel* m_pPanel` — associated UI panel whose vtable slot 0 (`GetPrimaryControl`) returns a `CUIControl*`.
 * - `pSender` (`[esp+0x4]`): sender/control pointer forwarded unchanged to `DispatchConfirmAction`.
 * - `pEvent` (`[esp+0x8]`): event token or code checked against `1` and `&g_ConfirmEventToken`.
 * - Callee-cleaned stack (`ret 0x8`).
 * 
 * Algorithm & Side Effects:
 * 1. Tests `pEvent == reinterpret_cast<CUIEventToken*>(1) || pEvent == &g_ConfirmEventToken`. If neither matches, returns immediately with no side effects.
 * 2. Calls `m_pPanel->GetPrimaryControl()` (vtable slot `+0x0`) and invokes `SetHighlightIndex(0)` on the returned `CUIControl*`.
 * 3. Invokes `this->DispatchConfirmAction(pSender, pEvent)` to complete screen confirmation and trigger follow-up GUI transitions.
 * 
 * Edge Cases & Codegen Notes:
 * - Assumes `m_pPanel` and the `CUIControl*` returned by vtable slot 0 are non-null whenever the event guard passes.
 * - MSVC 7.1 `/O2` evaluates and pushes the `0` argument for `SetHighlightIndex(0)` before issuing the virtual call `call DWORD PTR [eax]` (`GetPrimaryControl`, `ret 0`), then moves the returned pointer from `EAX` directly into `ECX` for the chained call.
 */

class CUIControl {
public:
    void SetHighlightIndex(char nIndex);
};

class CUIPanel {
public:
    virtual CUIControl* GetPrimaryControl();
};

struct CUIEventToken {
    int m_nReserved;
};

extern CUIEventToken g_ConfirmEventToken;

class CUIScreenHandler {
public:
    unsigned char m_pad00[0x28];
    CUIPanel* m_pPanel;

    void OnActionConfirmed(void* pSender, CUIEventToken* pEvent);
    void DispatchConfirmAction(void* pSender, CUIEventToken* pEvent);
};

void CUIScreenHandler::OnActionConfirmed(void* pSender, CUIEventToken* pEvent) {
    if (pEvent == reinterpret_cast<CUIEventToken*>(1) || pEvent == &g_ConfirmEventToken) {
        m_pPanel->GetPrimaryControl()->SetHighlightIndex(0);
        DispatchConfirmAction(pSender, pEvent);
    }
}
