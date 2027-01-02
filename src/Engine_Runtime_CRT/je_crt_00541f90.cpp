// Function: je_crt_00541f90
// Address:  0x00541f90 (190 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T09:57:05.488Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00541f90
/*
 * Notes:
 * Panel selection handler, __thiscall (unused first argument, state), ret 0x8. It gets an object from the client app (app+0xa0) through 0x00424700 and calls 0x004b81f0 on it with 9, then with 8 if the first call returned 0. A negative state stops there. Otherwise 0x00541740 is called with 1. State 1 is stored at +0x1840 and passed to 0x00541f60. Every state is then passed to 0x00541130. Only state 2 continues: if +0x78 of the object at app+0xb4 is zero and the refetched client object has a nonzero +0x588, the value at +0x814 selects the action: -1 calls 0x0051bf00 with 6 on the pointer at this+0x28, anything else calls virtual slot +0x74 with (1, 1). All names are inferred placeholders.
 */

class CNWSModule {
public:
    char m_pad000[0x588];
    int m_bAreaLoaded;   // +0x588
    char m_pad58c[0x288];
    int m_nPendingMovie; // +0x814

    int PlaySoundSet(int nSound);
};

class CClientExoApp {
public:
    CNWSModule* GetModule();
};

class CGuiInGame {
public:
    char m_pad00[0x78];
    int m_bModalActive; // +0x78
};

class CAppManager {
public:
    char m_pad00[0xa0];
    CClientExoApp* m_pClientExoApp; // +0xa0
    char m_padA4[0x10];
    CGuiInGame* m_pGuiInGame;       // +0xb4

    CClientExoApp* GetClientExoApp() { return m_pClientExoApp; }
    CGuiInGame* GetGuiInGame() { return m_pGuiInGame; }
};

extern CAppManager* g_pAppManager;

class CGuiManager {
public:
    void ShowPanel(int nPanel);
};

class CMainMenuPanel {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1c();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2c();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3c();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4c();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5c();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6c();
    virtual void Slot70();
    virtual void SetActive(int bActive, int bForce); // +0x74

    char m_pad04[0x24];
    CGuiManager* m_pManager; // +0x28
    char m_pad2c[0x1814];
    int m_nState;            // +0x1840

    void ResetButtons(int bReset);
    void StartGame(int nState);
    void SetState(int nState);
    void OnSelect(int nControl, int nState);
};

void CMainMenuPanel::OnSelect(int nControl, int nState) {
    CNWSModule* pModule = g_pAppManager->GetClientExoApp()->GetModule();
    if (pModule && !pModule->PlaySoundSet(9)) {
        pModule->PlaySoundSet(8);
    }
    if (nState < 0) {
        return;
    }

    ResetButtons(1);
    int bHandled = 0;
    if (nState != 2) {
        if (nState == 1) {
            m_nState = nState;
            StartGame(nState);
        }
        bHandled = 1;
    }
    SetState(nState);

    if (!bHandled && !g_pAppManager->GetGuiInGame()->m_bModalActive) {
        CNWSModule* pCurrent = g_pAppManager->GetClientExoApp()->GetModule();
        if (pCurrent && pCurrent->m_bAreaLoaded) {
            if (pCurrent->m_nPendingMovie == -1) {
                m_pManager->ShowPanel(6);
            } else {
                SetActive(1, 1);
            }
        }
    }
}
