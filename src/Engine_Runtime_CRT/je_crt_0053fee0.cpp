// Function: je_crt_0053fee0
// Address:  0x0053fee0 (150 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:21:03.801Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053fee0
/*
 * Notes:
 * CCharGenConfirmPanel::OnActionTriggered (0x0053fee0, 150 bytes, __thiscall, 2 stack args, ret 0x8) handles a confirmation-gated action event in the Aurora GUI subsystem, either opening modal confirmation dialog panel 7 or invoking OnConfirmDialog directly.
 * 
 * Parameters & object layout:
 * - nParam: first stack argument (forwarded directly to OnConfirmDialog when confirmation is bypassed).
 * - pSource: second stack argument (const void* / trigger tag), accepted when equal to sentinel value 1 or &g_nAlternateTrigger.
 * - CCharGenConfirmPanel: m_pHost (CGuiHost*) at +0x28, m_bRequireConfirmation (int) at +0x4568.
 * - CGuiDialogPanel: m_EventDispatcher (CGuiEventDispatcher) embedded at +0x2C4; SetPromptStrRef sets the dialog message string reference.
 * 
 * Algorithm & side effects:
 * 1. Ignores the event and returns immediately if pSource is neither sentinel 1 nor &g_nAlternateTrigger.
 * 2. Checks m_bRequireConfirmation (+0x4568). When non-zero:
 *    - Creates modal dialog panel 7 via m_pHost->GetGuiManager()->CreatePanel(7, 0).
 *    - Fetches panel 7 via GetPanel(7) and sets its localized prompt string reference to 0x11DAB (73131).
 *    - Registers &CCharGenConfirmPanel::OnConfirmDialog on m_EventDispatcher for event IDs 5, 9, and 0x29 (confirm/cancel/close actions).
 * 3. When m_bRequireConfirmation is zero, bypasses the modal dialog and invokes this->OnConfirmDialog(nParam, pSource) directly.
 * 
 * Compiler codegen:
 * - Defining CCharGenConfirmPanel prior to the member-function pointer typedef ensures MSVC 7.1 uses the 4-byte single-inheritance member-pointer representation, emitting direct `push <addr>` immediates for all three RegisterCallback calls.
 * - MSVC CSEs `&pDialog->m_EventDispatcher` into EDI via `add edi, 0x2c4` once `pDialog` is no longer live after SetPromptStrRef.
 */

#include "je_common.h"

struct CGuiManager;

struct CGuiHost {
    virtual CGuiManager* GetGuiManager(); // +0x00
};

extern int g_nAlternateTrigger;

struct CCharGenConfirmPanel {
    uint8_t m_pad00[0x28];
    CGuiHost* m_pHost;           // +0x28
    uint8_t m_pad2C[0x453C];
    int m_bRequireConfirmation;  // +0x4568

    void OnConfirmDialog(int nParam, const void* pSource);
    void OnActionTriggered(int nParam, const void* pSource);
};

typedef void (CCharGenConfirmPanel::*GuiCallbackFn)(int nParam, const void* pSource);

struct CGuiEventDispatcher {
    void RegisterCallback(int nEventID, CCharGenConfirmPanel* pTarget, GuiCallbackFn pfnCallback);
};

struct CGuiDialogPanel {
    uint8_t m_pad00[0x2C4];
    CGuiEventDispatcher m_EventDispatcher; // +0x2C4

    void SetPromptStrRef(int nStrRef);
};

struct CGuiManager {
    void CreatePanel(int nPanelID, int nFlags);
    CGuiDialogPanel* GetPanel(int nPanelID);
};

void CCharGenConfirmPanel::OnActionTriggered(int nParam, const void* pSource) {
    if (pSource == reinterpret_cast<const void*>(1) || pSource == &g_nAlternateTrigger) {
        if (m_bRequireConfirmation != 0) {
            m_pHost->GetGuiManager()->CreatePanel(7, 0);

            CGuiManager* pGui = m_pHost->GetGuiManager();
            CGuiDialogPanel* pDialog = pGui->GetPanel(7);
            pDialog->SetPromptStrRef(0x11DAB);
            pDialog->m_EventDispatcher.RegisterCallback(5, this, &CCharGenConfirmPanel::OnConfirmDialog);
            pDialog->m_EventDispatcher.RegisterCallback(9, this, &CCharGenConfirmPanel::OnConfirmDialog);
            pDialog->m_EventDispatcher.RegisterCallback(0x29, this, &CCharGenConfirmPanel::OnConfirmDialog);
        } else {
            OnConfirmDialog(nParam, pSource);
        }
    }
}
