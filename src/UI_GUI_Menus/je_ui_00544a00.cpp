// Function: je_ui_00544a00
// Address:  0x00544a00 (383 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:38:56.288Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00544a00
/*
 * Notes:
 * CPanelControlDisplay::OnBackButtonClicked handles leaving the key-binding options screen, prompting the player with a confirmation modal if any control binding was modified. Parameters: implicit this pointer in ecx (CPanelControlDisplay*), int nEventType, and int nControlId. It ignores events unless nControlId equals 1 or &g_nBackControlSentinel. It then compares all 36 (0x24) action bindings across banks 1 and 2 between m_cPendingInputMap (+0x34c0) and g_pAppManager->m_cActiveInputMap (+0x604). If any binding differs, it opens modal dialog 7, asserts that FindModalPanel(7) succeeded (cpanelcontroldisplay.cpp line 0x55d), configures prompt TLK 0x1a1ef and button labels 0x8980/0x8981, and binds OnConfirmDiscardBindings and OnCancelDiscardBindings to events 5 and 0x29 on both buttons. Otherwise it closes panel 0x5b and, if m_bInGameActive (+0x88) is zero, tail-calls OpenModalPanel(0xd, 0) to return to the parent menu.
 */

struct CAssertHandler {
    void LogAssert(int nLine, const char* pFile, const char* pMsg);
};
struct CExoGlobals {
    unsigned int m_pad00[2];
    CAssertHandler* m_pAssertHandler;
};
extern CExoGlobals* g_pExoGlobals;

struct CInputMappingTable {
    unsigned int m_nDummy;
    int GetKeyBinding(int nActionIndex, int nBankIndex);
};

struct CGuiTextControl {
    unsigned int m_nDummy;
    void SetTextByStrRef(unsigned int nStrRef);
};

struct CGuiButtonControl {
    unsigned int m_nDummy;
    void SetEventCallback(int nEventId, void* pTarget, void* pCallback);
};

struct CConfirmModalPanel {
    unsigned int m_pad00[177];
    CGuiButtonControl m_cConfirmButton;
    unsigned int m_pad2C8[162];
    CGuiTextControl m_cConfirmLabel;
    unsigned int m_pad554[13];
    CGuiButtonControl m_cCancelButton;
    unsigned int m_pad58C[162];
    CGuiTextControl m_cCancelLabel;

    void SetPromptStrRef(unsigned int nStrRef);
};

struct CGuiManager {
    unsigned int m_pad00[34];
    int m_bInGameActive;

    void OpenModalPanel(int nPanelId, int nFlags);
    CConfirmModalPanel* FindModalPanel(int nPanelId);
    void ClosePanelById(int nPanelId);
};

struct CAppManager {
    unsigned int m_pad00[45];
    CGuiManager* m_pGuiManager;
    unsigned int m_padB8[339];
    CInputMappingTable m_cActiveInputMap;
};

extern CAppManager* g_pAppManager;
extern unsigned int g_nBackControlSentinel;

void OnConfirmDiscardBindings();
void OnCancelDiscardBindings();

struct CPanelControlDisplay {
    unsigned int m_pad00[3376];
    CInputMappingTable m_cPendingInputMap;

    void OnBackButtonClicked(int nEventType, int nControlId);
};

void CPanelControlDisplay::OnBackButtonClicked(int nEventType, int nControlId) {
    CInputMappingTable* pActiveMap = &g_pAppManager->m_cActiveInputMap;
    int bHasChanges = 0;
    if (nControlId != 1 && nControlId != (int)&g_nBackControlSentinel) {
        return;
    }
    for (int nBank = 1; nBank < 3; ++nBank) {
        for (int nAction = 0; nAction < 0x24; ++nAction) {
            if (pActiveMap->GetKeyBinding(nAction, nBank) != m_cPendingInputMap.GetKeyBinding(nAction, nBank)) {
                bHasChanges = 1;
                break;
            }
        }
    }
    if (bHasChanges != 0) {
        g_pAppManager->m_pGuiManager->OpenModalPanel(7, 0);
        CConfirmModalPanel* pModal = g_pAppManager->m_pGuiManager->FindModalPanel(7);
        if (pModal == 0) {
            g_pExoGlobals->m_pAssertHandler->LogAssert(0x55d, ".\\cpanelcontroldisplay.cpp", 0);
        }
        pModal->SetPromptStrRef(0x1a1ef);
        pModal->m_cConfirmLabel.SetTextByStrRef(0x8980);
        pModal->m_cCancelLabel.SetTextByStrRef(0x8981);
        pModal->m_cConfirmButton.SetEventCallback(5, this, (void*)&OnConfirmDiscardBindings);
        pModal->m_cCancelButton.SetEventCallback(5, this, (void*)&OnCancelDiscardBindings);
        pModal->m_cConfirmButton.SetEventCallback(0x29, this, (void*)&OnConfirmDiscardBindings);
        pModal->m_cCancelButton.SetEventCallback(0x29, this, (void*)&OnCancelDiscardBindings);
    } else {
        g_pAppManager->m_pGuiManager->ClosePanelById(0x5b);
        if (g_pAppManager->m_pGuiManager->m_bInGameActive == 0) {
            g_pAppManager->m_pGuiManager->OpenModalPanel(0xd, 0);
        }
    }
}
