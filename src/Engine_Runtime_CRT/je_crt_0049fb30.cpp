// Function: je_crt_0049fb30
// Address:  0x0049fb30 (306 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:15:06.971Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0049fb30
/*
 * Notes:
 * ExecuteCommandShowFeedback is an NWScript GUI command. It zeros the active player XP and silver feedback counters and three related list counts, optionally pops a string argument from the VM stack, opens panel 0x2c if needed, selects mode 0x37, applies the feedback string, and shows the panel. Stack underflow returns -100. Modders changing the feedback panel ID or mode key should edit 0x2c and 0x37 together. Clearing additional player feedback lists requires extending the five zero stores from +0x11e8 through +0x1208. The by-value string argument is required so the panel method receives its own copy rather than a pointer to the VM temporary.
 */

struct CExoString {
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nField08;

    CExoString();
    CExoString(const CExoString& other);
    ~CExoString();
};

struct CFeedbackLists {
    unsigned char m_pad00[0x11e8];
    int m_nFeedbackXP;
    int m_nFeedbackSilver;
    int m_nFeedbackItemCount;
    unsigned char m_pad11F4[0x08];
    int m_nListBCount;
    unsigned char m_pad1200[0x08];
    int m_nListCCount;
};

struct CClientExoApp {
    CFeedbackLists* GetActivePlayer();
};

struct CVirtualMachine {
    int StackPopString(CExoString* pOut);
};

struct CGuiPanel {
    void SelectModeByKey(int nModeKey);
    void ApplyFeedbackString(CExoString sText);
    void ShowPanel(int bShow);
};

struct CGuiManager {
    CGuiPanel* GetPanel(int nPanelId);
    void LoadPanel(int nPanelId, int bForce);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CClientExoApp* m_pClientExoApp;
    unsigned char m_padA4[0x10];
    CGuiManager* m_pGuiManager;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CClientExoApp* GetClientExoApp() { return m_pClientExoApp; }
    CGuiManager* GetGuiManager() { return m_pGuiManager; }
};

extern CAppManager* g_pAppManager;

struct CNWVirtualMachineCommands {
    int ExecuteCommandShowFeedback(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandShowFeedback(int nCommandId, int nParameters) {
    CFeedbackLists* pPlayer = g_pAppManager->GetClientExoApp()->GetActivePlayer();
    if (pPlayer != 0) {
        pPlayer->m_nFeedbackXP = 0;
        pPlayer->m_nFeedbackSilver = 0;
        pPlayer->m_nFeedbackItemCount = 0;
        pPlayer->m_nListCCount = 0;
        pPlayer->m_nListBCount = 0;
    }

    CExoString sText;
    int nError = 0;
    if (nParameters > 0) {
        if (!g_pAppManager->GetVirtualMachine()->StackPopString(&sText)) {
            return -100;
        }
    }

    CGuiPanel* pPanel = g_pAppManager->GetGuiManager()->GetPanel(0x2c);
    if (pPanel == 0) {
        g_pAppManager->GetGuiManager()->LoadPanel(0x2c, 0);
    }
    pPanel = g_pAppManager->GetGuiManager()->GetPanel(0x2c);
    pPanel->SelectModeByKey(0x37);
    pPanel->ApplyFeedbackString(sText);
    pPanel->ShowPanel(1);
    return nError;
}
