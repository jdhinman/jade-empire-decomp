// Function: je_ui_0053d210
// Address:  0x0053d210 (202 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:18:41.184Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0053d210
/*
 * Notes:
 * Helper method on a GUI panel that opens and configures the modal confirmation dialog (panel ID 0x12d). It accepts a 12-byte CExoString message by value (guarded by SEH state 0 on entry and destroyed before return) and an integer mode flag. It calls CGuiManager::PushPanel(0x12d) via g_pGameApp+0xb4, then retrieves the active confirmation dialog pointer from CGuiManager+0x54, logging an assertion at line 0x56b if null. Next, it writes (nMode == 1) as a 0/1 integer into dialog+0x1768, registers two callback handlers targeting this panel, and passes a by-value copy of sMessage to CGuiConfirmDialog::SetMessage. Modders can hook this method to intercept, customize, or auto-confirm in-game confirmation prompts.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CExoString {
public:
    CExoString(const CExoString& other);
    ~CExoString();
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nCapacity;
};

class CAssertLogger {
public:
    void LogAssert(int32_t nLine, const char* szFile, int32_t nFlags);
};

struct CEngineApp {
    uint32_t m_pad00[2];
    CAssertLogger* m_pLogger;
};

extern CEngineApp* g_pEngineApp;

class CGuiPanel;

class CGuiConfirmDialog {
public:
    uint8_t m_pad00[0x1768];
    int32_t m_bMode1768;

    void SetCallback(CGuiPanel* pTarget, const char* szName);
    void SetMessage(CExoString sMessage);
};

class CGuiManager {
public:
    uint8_t m_pad00[0x54];
    CGuiConfirmDialog* m_pDialog54;

    void PushPanel(int32_t nPanelId);
};

struct CGameApp {
    uint8_t m_pad00[0xb4];
    CGuiManager* m_pGuiManager;

    CGuiManager* GetGuiManager() { return m_pGuiManager; }
};

extern CGameApp* g_pGameApp;
inline CGameApp* GetGameApp() { return g_pGameApp; }

class CGuiPanel {
public:
    void ShowConfirmDialog(CExoString sMessage, int32_t nMode);
};

void CGuiPanel::ShowConfirmDialog(CExoString sMessage, int32_t nMode) {
    GetGameApp()->GetGuiManager()->PushPanel(0x12d);
    CGuiConfirmDialog* pDialog = g_pGameApp->GetGuiManager()->m_pDialog54;
    if (!pDialog) {
        g_pEngineApp->m_pLogger->LogAssert(0x56b, "GuiPanel.cpp", 0);
    }
    pDialog->m_bMode1768 = (nMode == 1);
    pDialog->SetCallback(this, "OnConfirmYes");
    pDialog->SetCallback(this, "OnConfirmNo");
    pDialog->SetMessage(sMessage);
}
