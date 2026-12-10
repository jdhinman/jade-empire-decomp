// Function: je_ui_00587e10
// Address:  0x00587e10 (360 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:27:33.026Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00587e10
/*
 * Notes:
 * CPanelStyleLevelUp::OnExitRequested handles exit requests on the martial-arts style level-up panel (`cpanelstylelevelup.cpp`), opening a discard-changes confirmation dialog if points have been allocated or cleaning up panel overlays and refreshing the parent panel otherwise.
 * 
 * Parameters & Key Offsets:
 * - `this` (`CPanelStyleLevelUp*`, in `ecx`/`edi`): holds owned helper object `m_pHelperObj` at `+0xd4`, `m_nRemainingPoints` at `+0x3134`, and `m_nInitialPoints` at `+0x313c`.
 * - `pEvent` (`void*`): event token checked against `(void*)1` and `&g_ExitEventToken` (`0x75b528`); ignored if neither matches.
 * - `CGuiConfirmDialog` (`esi`): stores confirm dispatcher at `+0x2c4`, confirm button at `+0x550`, cancel dispatcher at `+0x588`, and cancel button at `+0x814`.
 * - `CGuiManager`: stores `m_pOverlayA` at `+0x60` and `m_pOverlayB` at `+0x70`, each exposing virtual `Dismiss(0)` at vtable `+0x44`.
 * 
 * Algorithm & Side Effects:
 * If `m_nRemainingPoints != m_nInitialPoints`, opens confirmation dialog panel `7`, fetches it (asserting at `cpanelstylelevelup.cpp:1271` if null), assigns prompt `0x4ce4` and button labels `0x78`/`0x79`, and registers confirm/cancel callbacks for events `5` and `41`. Otherwise deletes and clears `m_pHelperObj`, dismisses and clears `m_pOverlayA` and `m_pOverlayB` on `g_pAppManager->m_pGuiManager`, and calls `RefreshDisplay()` on panel `27` if present.
 * 
 * Codegen Notes:
 * Inlining `CGuiManager::DismissOverlayA()` and `DismissOverlayB()` keeps `CGuiManager*` in `esi` across each virtual `Dismiss(0)` call without reloading `g_pAppManager`, matching all 107 instructions on Turn 2.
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

class CGuiTextButton {
public:
    void SetLabelStrRef(unsigned long nStrRef);
};

class CGuiEventDispatcher {
public:
    void RegisterCallback(int nEventId, void* pTarget, void (*pCallback)());
};

class CGuiConfirmDialog {
public:
    int m_nPad0[177];
    CGuiEventDispatcher m_ConfirmDispatcher;
    int m_nPad2C8[162];
    CGuiTextButton m_ConfirmBtn;
    int m_nPad554[13];
    CGuiEventDispatcher m_CancelDispatcher;
    int m_nPad58C[162];
    CGuiTextButton m_CancelBtn;

    void SetMessageStrRef(unsigned long nStrRef);
};

class CGuiOverlay {
public:
    virtual void VSlot0();
    virtual void VSlot1();
    virtual void VSlot2();
    virtual void VSlot3();
    virtual void VSlot4();
    virtual void VSlot5();
    virtual void VSlot6();
    virtual void VSlot7();
    virtual void VSlot8();
    virtual void VSlot9();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void Dismiss(int nFlag);
};

class CGuiSubPanel {
public:
    void RefreshDisplay();
};

class CGuiManager {
public:
    int m_nPad0[24];
    CGuiOverlay* m_pOverlayA;
    int m_nPad64[3];
    CGuiOverlay* m_pOverlayB;

    void DismissOverlayA() {
        if (m_pOverlayA) {
            m_pOverlayA->Dismiss(0);
            m_pOverlayA = 0;
        }
    }

    void DismissOverlayB() {
        if (m_pOverlayB) {
            m_pOverlayB->Dismiss(0);
            m_pOverlayB = 0;
        }
    }

    void ShowPanel(int nPanelId, int nFlag);
    void* GetPanel(int nPanelId);
};

class CAppManager {
public:
    int m_nPad0[45];
    CGuiManager* m_pGuiManager;
};

extern CAppManager* g_pAppManager;
extern int g_ExitEventToken;

extern "C" {
    void StyleLevelUpConfirmCallback();
    void StyleLevelUpCancelCallback();
}

class CGuiHelperObject {
public:
    virtual ~CGuiHelperObject();
};

class CPanelStyleLevelUp {
public:
    int m_nPad0[53];
    CGuiHelperObject* m_pHelperObj;
    int m_nPadD8[3095];
    int m_nRemainingPoints;
    int m_nPad3138;
    int m_nInitialPoints;

    void OnExitRequested(void* pSender, void* pEvent);
};

void CPanelStyleLevelUp::OnExitRequested(void* pSender, void* pEvent) {
    if (pEvent != (void*)1 && pEvent != (void*)&g_ExitEventToken) {
        return;
    }

    if (m_nRemainingPoints != m_nInitialPoints) {
        g_pAppManager->m_pGuiManager->ShowPanel(7, 0);
        CGuiConfirmDialog* pDlg = (CGuiConfirmDialog*)g_pAppManager->m_pGuiManager->GetPanel(7);
        if (!pDlg) {
            g_pExoBase->m_pErrorHandler->AssertFailed(1271, ".\\cpanelstylelevelup.cpp", 0);
        }
        pDlg->SetMessageStrRef(0x4ce4);
        pDlg->m_ConfirmBtn.SetLabelStrRef(0x78);
        pDlg->m_CancelBtn.SetLabelStrRef(0x79);
        pDlg->m_ConfirmDispatcher.RegisterCallback(5, this, &StyleLevelUpConfirmCallback);
        pDlg->m_CancelDispatcher.RegisterCallback(5, this, &StyleLevelUpCancelCallback);
        pDlg->m_ConfirmDispatcher.RegisterCallback(41, this, &StyleLevelUpConfirmCallback);
        pDlg->m_CancelDispatcher.RegisterCallback(41, this, &StyleLevelUpCancelCallback);
    } else {
        if (m_pHelperObj) {
            delete m_pHelperObj;
            m_pHelperObj = 0;
        }
        g_pAppManager->m_pGuiManager->DismissOverlayA();
        g_pAppManager->m_pGuiManager->DismissOverlayB();
        if (g_pAppManager->m_pGuiManager->GetPanel(27)) {
            ((CGuiSubPanel*)g_pAppManager->m_pGuiManager->GetPanel(27))->RefreshDisplay();
        }
    }
}
