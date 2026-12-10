// Function: je_crt_00563bc0
// Address:  0x00563bc0 (101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:38:06.779Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00563bc0
/*
 * Notes:
 * CJournalScreen::OnControlEvent handles UI activation events when the triggered control identifier matches either the constant handle 1 or the global trigger control address (&g_nTriggerControlSentinel). If m_nItemCount (stored at offset +0x4d70) is positive, it closes screen ID 7 via g_pAppManager->m_pGuiManager->CloseScreen(7, 0) (through +0xb4), fetches the active dialog's CGuiTextBox pointer at m_pGuiManager->m_pDialog (+0x8c)->m_pTextBox (+0x1c), sets its localized TLK string reference to 0x10545 (66885), and makes the text box visible via SetVisible(1). When m_nItemCount <= 0, it forwards both arguments to HandleFallbackEvent via sibling tail-call optimization (jmp), and ignores all other control handles.
 */

struct CGuiTextBox {
    void SetStringRef(unsigned int nStrRef);
    void SetVisible(int bVisible);
};

struct CGuiDialog {
    unsigned int m_pad00[7];
    CGuiTextBox* m_pTextBox;
};

struct CGuiManager {
    unsigned int m_pad00[35];
    CGuiDialog* m_pDialog;

    void CloseScreen(int nScreenId, int nFlag);
};

struct CAppManager {
    unsigned int m_pad00[45];
    CGuiManager* m_pGuiManager;
};

extern CAppManager* g_pAppManager;
extern unsigned int g_nTriggerControlSentinel;

struct CJournalScreen {
    unsigned int m_pad00[4956];
    int m_nItemCount;

    void HandleFallbackEvent(int nEventType, void* pControl);
    void OnControlEvent(int nEventType, void* pControl);
};

void CJournalScreen::OnControlEvent(int nEventType, void* pControl) {
    if (pControl == (void*)1 || pControl == &g_nTriggerControlSentinel) {
        if (m_nItemCount > 0) {
            g_pAppManager->m_pGuiManager->CloseScreen(7, 0);
            CGuiTextBox* pBox = g_pAppManager->m_pGuiManager->m_pDialog->m_pTextBox;
            pBox->SetStringRef(0x10545);
            pBox->SetVisible(1);
        } else {
            HandleFallbackEvent(nEventType, pControl);
        }
    }
}
