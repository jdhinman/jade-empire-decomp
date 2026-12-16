// Function: je_crt_00409940
// Address:  0x00409940 (419 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:39:27.708Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00409940
/*
 * Notes:
 * Dispatches on the active client context state type in CClientExoApp::UpdateContextPanel to lazily load GUI panel 65 (0x41), configure its display mode, layout type, entry ID, and prompt value, and activate overlay input mode.
 * 
 * Parameters & Struct Layout:
 * - this (CClientExoApp* in ECX): SContextState* m_pContextState at offset +0xeb94.
 * - SContextState: int m_nStateType (+0x0), int m_nEntryId (+0x4), int m_nPromptValue (+0x60).
 * - g_pAppManager (global CAppManager*): CGuiManager* m_pGuiManager at offset +0xb4.
 * - Return value (int): always returns 0.
 * 
 * Algorithm & Side Effects:
 * - Returns 0 immediately if m_pContextState is NULL.
 * - Switches on m_pContextState->m_nStateType via a 5-entry jump table (cases 1..5, with case 2 and default returning 0):
 *   - Cases 3 & 4: ensures panel 65 is loaded (LoadPanel(65, 0) if GetPanel(65) is NULL), sets display mode 30 (0x1e) and layout type 2, sets entry ID and prompt value, and calls SetOverlayInputMode(0, 1).
 *   - Case 1: same setup with display mode 2 and layout type 1.
 *   - Case 5: same setup with display mode 9 and layout type 1.
 * 
 * Compiler Codegen:
 * - Inline accessors GetGuiManager(), GetEntryId(), and GetPromptValue() align MSVC 7.1's scratch register allocation (eax/ecx/edx), enabling cross-jumping/tail-merging of cases 1 and 5 from SetDisplayMode onward and merging SetPromptValue + SetOverlayInputMode across all active cases.
 */

#include "je_common.h"

struct CGuiPanel {
    void SetDisplayMode(int nMode);
    void SetLayoutType(int nType);
    void SetEntryId(int nId);
    void SetPromptValue(int nValue, int nFlags);
};

struct CGuiManager {
    CGuiPanel* GetPanel(int nPanelId);
    void LoadPanel(int nPanelId, int nFlags);
};

struct CAppManager {
    unsigned char m_pad00[0xb4];
    CGuiManager* m_pGuiManager;
    CGuiManager* GetGuiManager() { return m_pGuiManager; }
};

extern CAppManager* g_pAppManager;
extern void SetOverlayInputMode(int nArg0, int nArg1);

struct SContextState {
    int m_nStateType;
    int m_nEntryId;
    unsigned char m_pad08[0x58];
    int m_nPromptValue;

    int GetEntryId() { return m_nEntryId; }
    int GetPromptValue() { return m_nPromptValue; }
};

class CClientExoApp {
public:
    unsigned char m_pad00[0xeb94];
    SContextState* m_pContextState;

    int UpdateContextPanel();
};

int CClientExoApp::UpdateContextPanel() {
    if (m_pContextState != NULL) {
        switch (m_pContextState->m_nStateType) {
        case 3:
        case 4:
            if (!g_pAppManager->GetGuiManager()->GetPanel(65)) {
                g_pAppManager->GetGuiManager()->LoadPanel(65, 0);
            }
            g_pAppManager->GetGuiManager()->GetPanel(65)->SetDisplayMode(30);
            g_pAppManager->GetGuiManager()->GetPanel(65)->SetLayoutType(2);
            g_pAppManager->GetGuiManager()->GetPanel(65)->SetEntryId(m_pContextState->GetEntryId());
            g_pAppManager->GetGuiManager()->GetPanel(65)->SetPromptValue(m_pContextState->GetPromptValue(), 0);
            SetOverlayInputMode(0, 1);
            break;

        case 1:
            if (!g_pAppManager->GetGuiManager()->GetPanel(65)) {
                g_pAppManager->GetGuiManager()->LoadPanel(65, 0);
            }
            g_pAppManager->GetGuiManager()->GetPanel(65)->SetDisplayMode(2);
            g_pAppManager->GetGuiManager()->GetPanel(65)->SetLayoutType(1);
            g_pAppManager->GetGuiManager()->GetPanel(65)->SetEntryId(m_pContextState->GetEntryId());
            g_pAppManager->GetGuiManager()->GetPanel(65)->SetPromptValue(m_pContextState->GetPromptValue(), 0);
            SetOverlayInputMode(0, 1);
            break;

        case 5:
            if (!g_pAppManager->GetGuiManager()->GetPanel(65)) {
                g_pAppManager->GetGuiManager()->LoadPanel(65, 0);
            }
            g_pAppManager->GetGuiManager()->GetPanel(65)->SetDisplayMode(9);
            g_pAppManager->GetGuiManager()->GetPanel(65)->SetLayoutType(1);
            g_pAppManager->GetGuiManager()->GetPanel(65)->SetEntryId(m_pContextState->GetEntryId());
            g_pAppManager->GetGuiManager()->GetPanel(65)->SetPromptValue(m_pContextState->GetPromptValue(), 0);
            SetOverlayInputMode(0, 1);
            break;
        }
    }
    return 0;
}
