// Function: je_crt_0056f0e0
// Address:  0x0056f0e0 (472 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:41:52.653Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056f0e0
/*
 * Notes:
 * CGuiSaveLoadPanel::OnConfirmLoad (0x0056f0e0, 472 B) handles confirmation of a load-game action from the save/load confirmation dialog (panel 0x2c), dispatching either a debug auto-load event or a standard save-slot load event after configuring the loading progress overlay (panel 0x41).
 * 
 * Parameters & Key Structures:
 * - this (ecx): CGuiSaveLoadPanel instance (unused in body); takes two unused stack parameters (ret 0x8).
 * - CAppEventBase (0x64 B): application event base containing m_nEventType (+0x00), m_nParam1 (+0x04), m_nParam2 (+0x08), m_nParam3 (+0x0c), embedded CSaveSlotRef (+0x10..+0x20), and m_nSaveId (+0x60).
 * - CLoadSaveEvent (0x6c B): derives from CAppEventBase with m_nEventType = 1, m_nFlag64 (+0x64), and m_nFlag68 (+0x68).
 * - g_pApp (0x0076c924): CClientExoApp singleton with m_pInternal (+0xa0 -> m_pGameWorld at +0x120) and m_pGuiManager (+0xb4).
 * 
 * Algorithm & Side Effects:
 * 1. Queries INI setting Debug/AutoLoad via GetIniInt (0x00597fd0). If non-zero, allocates a CAppEventBase(7) and posts it directly via g_pApp->PostEvent (0x00409600).
 * 2. Otherwise, shows loading screen panel 0x41 (0x005653b0), configures its active/cancel/title(0x29b)/progress(-1, 1) states via GetPanel(0x41) (0x0055d9f0), and reads m_nLoadSlot (+0x1098) and m_nLoadSaveId (+0x109c).
 * 3. Allocates CLoadSaveEvent; if m_pGameWorld is non-null and its transition flag (+0x2aae0) is set, sets pEvent->m_nFlag64 = 1. If m_pGameWorld is non-null, sets m_bLoading (+0x3d8) = 1. Populates m_nParam1 and m_nSaveId, and posts pEvent.
 * 4. Hides confirmation dialog panel 0x2c (0x005613a0).
 * 
 * Compiler Codegen Notes:
 * Modeling CSaveSlotRef as an embedded member struct at +0x10 reproduces the exact member-before-body constructor initialization order, while passing new CAppEventBase(7) directly into PostEvent matches the duplicated null-check call site.
 */

struct CSaveSlotRef {
    int m_nSlotId;
    int m_nField04;
    int m_nField08;
    int m_nField0c;
    unsigned char m_bFlag10;

    CSaveSlotRef()
        : m_nSlotId(-1), m_nField04(0), m_nField08(0), m_nField0c(0), m_bFlag10(0) {}
};

struct CAppEventBase {
    int m_nEventType;
    int m_nParam1;
    int m_nParam2;
    int m_nParam3;
    CSaveSlotRef m_SlotRef;
    unsigned char m_pad24[0x60 - 0x24];
    int m_nSaveId;

    CAppEventBase(int nType) {
        m_nParam1 = -1;
        m_nParam2 = -1;
        m_nParam3 = 0;
        m_nSaveId = -1;
        m_nEventType = nType;
    }
};

struct CLoadSaveEvent : public CAppEventBase {
    int m_nFlag64;
    int m_nFlag68;

    CLoadSaveEvent() : CAppEventBase(1) {
        m_nFlag64 = 0;
        m_nFlag68 = 0;
    }
};

struct CGuiLoadScreen {
    unsigned char m_pad0000[0x1098];
    int m_nLoadSlot;
    int m_nLoadSaveId;

    void SetActiveFlag(int bActive);
    void SetCancelEnabled(int bEnabled);
    void SetStatusStrRef(int nStrRef);
    void SetProgressState(int nState, int bForce);
};

struct CGuiManager {
    void ShowPanel(int nPanelId, int nArg);
    CGuiLoadScreen* GetPanel(int nPanelId);
    void HidePanel(int nPanelId);
};

struct CGameWorld {
    unsigned char m_pad00000[0x3d8];
    unsigned char m_bLoading;
    unsigned char m_pad003d9[0x2aae0 - 0x3d9];
    unsigned char m_bInTransition;
};

struct CClientExoAppInternal {
    unsigned char m_pad000[0x120];
    CGameWorld* m_pGameWorld;
};

struct CClientExoApp {
    unsigned char m_pad00[0xa0];
    CClientExoAppInternal* m_pInternal;
    unsigned char m_padA4[0xb4 - 0xa4];
    CGuiManager* m_pGuiManager;

    void PostEvent(CAppEventBase* pEvent, int nPriority);
};

extern CClientExoApp* g_pApp;
extern int GetIniInt(const char* pszSection, const char* pszKey, int nArg3, int nArg4, int nDefault);

struct CGuiSaveLoadPanel {
    void OnConfirmLoad(int nArg1, int nArg2);
};

void CGuiSaveLoadPanel::OnConfirmLoad(int nArg1, int nArg2) {
    if (GetIniInt("Debug", "AutoLoad", 0, 0, 1)) {
        g_pApp->PostEvent(new CAppEventBase(7), 0);
    } else {
        g_pApp->m_pGuiManager->ShowPanel(0x41, 0);
        g_pApp->m_pGuiManager->GetPanel(0x41)->SetActiveFlag(1);
        g_pApp->m_pGuiManager->GetPanel(0x41)->SetCancelEnabled(0);
        g_pApp->m_pGuiManager->GetPanel(0x41)->SetStatusStrRef(0x29b);
        g_pApp->m_pGuiManager->GetPanel(0x41)->SetProgressState(-1, 1);
        int nSlot = g_pApp->m_pGuiManager->GetPanel(0x41)->m_nLoadSlot;
        int nSaveId = g_pApp->m_pGuiManager->GetPanel(0x41)->m_nLoadSaveId;
        CLoadSaveEvent* pEvent = new CLoadSaveEvent();
        if (g_pApp->m_pInternal->m_pGameWorld != 0 &&
            g_pApp->m_pInternal->m_pGameWorld->m_bInTransition != 0) {
            pEvent->m_nFlag64 = 1;
        }
        if (g_pApp->m_pInternal->m_pGameWorld != 0) {
            g_pApp->m_pInternal->m_pGameWorld->m_bLoading = 1;
        }
        pEvent->m_nParam1 = nSlot;
        pEvent->m_nSaveId = nSaveId;
        g_pApp->PostEvent(pEvent, 0);
    }
    g_pApp->m_pGuiManager->HidePanel(0x2c);
}
