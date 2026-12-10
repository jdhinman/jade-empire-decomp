// Function: je_ui_00572f40
// Address:  0x00572f40 (354 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:03:22.507Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00572f40
/*
 * Notes:
 * CPanelOptions::OnBackPressed handles backing out of the options menu panel in `cpaneloptions.cpp`, prompting the player with a confirmation dialog if any of the five tracked configuration settings have unsaved changes, or otherwise fading the background and dismissing the panel.
 * 
 * Parameters & Key Offsets:
 * - `this` (`CPanelOptions*`, in `ecx`/`edi`): holds `m_pGuiHost` (`CGuiHost*`) at `+0x28` and five cached baseline option integers (`m_nSavedOption0..4`) at `+0x24a4..+0x24b4`.
 * - `g_pAppManager` (`CAppManager*`, `0x76c924`): holds `m_pGuiManager` at `+0xb4` and the live option integers at `+0x7b4..+0x7c4`.
 * - `CGuiConfirmDialog` (`esi`): holds embedded `CGuiEventDispatcher` at `+0x2c4`, confirm button at `+0x550`, and cancel button at `+0x814`.
 * - `CGuiManager`: stores `m_nActiveState` at `+0x88`.
 * 
 * Algorithm & Side Effects:
 * Compares all five saved option fields against the live `CAppManager` fields into `bChanged`. If any differ, shows confirmation dialog panel `7`, fetches it (asserting at `cpaneloptions.cpp:6078` if null), sets prompt string ref `0x1fcb7`, sets confirm/cancel labels `0x8980`/`0x8981`, and registers the shared callback for events `5` and `41`. If unchanged, fades background panel `106` (`1.0f -> 0.0f`, delay `0.05f`, duration `0.5f`), hides panel `13`, and re-shows panel `8` when `m_nActiveState == 0`.
 * 
 * Codegen Notes:
 * Using inline `CAppManager::GetGuiManager()` resolves the `edi`/`esi` Chaitin-Briggs tie-break, and caching `CGuiManager* pGuiMgr = m_pGuiHost->GetGuiManager()` ensures `call [edx]` precedes `push 0x6a` for a 93/93 exact match.
 */

class CExoErrorHandler {
public:
    void AssertFailed(int nLine, const char* szFile, int nFlag);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoErrorHandler* m_pErrorHandler;
};

extern CExoBase* g_pExoBase;

class CGuiFadeControl {
public:
    void StartFade(float fStartAlpha, float fEndAlpha, float fDelay, float fDuration, int nArg5, int nArg6);
};

class CGuiBackgroundPanel {
public:
    int m_nPad0[32];
    CGuiFadeControl m_FadeControl;
};

class CGuiTextButton {
public:
    void SetLabelStrRef(unsigned long nStrRef);
};

class CPanelOptions;

class CGuiEventDispatcher {
public:
    void RegisterCallback(int nEventId, void* pTarget, void (*pCallback)());
};

class CGuiConfirmDialog {
public:
    int m_nPad0[177];
    CGuiEventDispatcher m_EventDispatcher;
    int m_nPad2c8[162];
    CGuiTextButton m_ConfirmBtn;
    int m_nPad554[176];
    CGuiTextButton m_CancelBtn;

    void SetMessageStrRef(unsigned long nStrRef);
};

class CGuiManager {
public:
    int m_nPad0[34];
    int m_nActiveState;

    void ShowPanel(int nPanelId, int nFlag);
    void HidePanel(int nPanelId);
    void* GetPanel(int nPanelId);
};

class CGuiHost {
public:
    virtual CGuiManager* GetGuiManager();
};

class CAppManager {
public:
    int m_nPad0[45];
    CGuiManager* m_pGuiManager;
    CGuiManager* GetGuiManager() { return m_pGuiManager; }
    int m_nPadB8[447];
    int m_nOption0;
    int m_nOption1;
    int m_nOption2;
    int m_nOption3;
    int m_nOption4;
};

extern CAppManager* g_pAppManager;

extern "C" void PanelOptionsConfirmCallback();

class CPanelOptions {
public:
    int m_nPad0[10];
    CGuiHost* m_pGuiHost;
    int m_nPad2C[2334];
    int m_nSavedOption0;
    int m_nSavedOption1;
    int m_nSavedOption2;
    int m_nSavedOption3;
    int m_nSavedOption4;

    void OnBackPressed();
};

void CPanelOptions::OnBackPressed() {
    int bChanged = 0;

    if (m_nSavedOption0 != g_pAppManager->m_nOption0) {
        bChanged = 1;
    }
    if (m_nSavedOption1 != g_pAppManager->m_nOption1) {
        bChanged = 1;
    }
    if (m_nSavedOption2 != g_pAppManager->m_nOption2) {
        bChanged = 1;
    }
    if (m_nSavedOption3 != g_pAppManager->m_nOption3) {
        bChanged = 1;
    }
    if (m_nSavedOption4 != g_pAppManager->m_nOption4) {
        bChanged = 1;
    }

    if (bChanged) {
        g_pAppManager->GetGuiManager()->ShowPanel(7, 0);
        CGuiConfirmDialog* pDlg = (CGuiConfirmDialog*)g_pAppManager->GetGuiManager()->GetPanel(7);
        if (!pDlg) {
            g_pExoBase->m_pErrorHandler->AssertFailed(6078, ".\\cpaneloptions.cpp", 0);
        }
        pDlg->SetMessageStrRef(0x1fcb7);
        pDlg->m_ConfirmBtn.SetLabelStrRef(0x8980);
        pDlg->m_CancelBtn.SetLabelStrRef(0x8981);
        pDlg->m_EventDispatcher.RegisterCallback(5, this, &PanelOptionsConfirmCallback);
        pDlg->m_EventDispatcher.RegisterCallback(41, this, &PanelOptionsConfirmCallback);
    } else {
        CGuiManager* pGuiMgr = m_pGuiHost->GetGuiManager();
        CGuiBackgroundPanel* pBg = (CGuiBackgroundPanel*)pGuiMgr->GetPanel(106);
        pBg->m_FadeControl.StartFade(1.0f, 0.0f, 0.05f, 0.5f, 0, 1);
        g_pAppManager->GetGuiManager()->HidePanel(13);
        if (g_pAppManager->GetGuiManager()->m_nActiveState == 0) {
            g_pAppManager->GetGuiManager()->ShowPanel(8, 0);
        }
    }
}
