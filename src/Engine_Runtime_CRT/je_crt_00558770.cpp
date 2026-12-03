// Function: je_crt_00558770
// Address:  0x00558770 (578 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T04:25:07.267Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00558770
/*
 * Notes:
 * CGuiSaveLoadPanel::OnButtonEvent (VA 0x00558770, Engine_Runtime_CRT.cpp) handles activation events on the save/load screen, validating the selected save slot, checking for save corruption, and either prompting for confirmation or executing the load directly.
 * 
 * Event filtering and audio: returns early unless nEventId equals 1 or the secondary activation event ID. Plays a UI click sound via the global sound manager using an implicit CExoString temporary on channel -1.
 * 
 * Slot resolution and copy: if pControl matches the panel Load button at +0x19d4, fetches the active CGuiSaveSlot from the save list at +0xd4; otherwise treats pControl as the slot directly. Returns if null or if virtual IsValidSlot (vtable +0x48) fails. Copies the slot title (+0x4cc -> +0x2ab4) and save path (+0x28c -> +0x2ac0).
 * 
 * Corrupt save and confirmation dialogs: if g_pSaveManager->IsSaveCorrupt(&m_sSelectedPath) returns true, opens confirmation panel 7 with StrRef 0x1fe64, enables single-button mode, and binds click/hover callbacks on its OK button (+0x2c4). Otherwise queries the player object from g_pGameApp->m_pRules->GetPlayer() and checks flags 8 and 9; if currently in-game (m_pGuiManager->m_nInGame != 0) and neither flag is set, opens panel 7, sets token 0 to the save path, sets StrRef 0x76, and binds events 5, 9, and 0x29 on the OK button. Otherwise invokes ExecuteLoad(pSlot, nEventId) immediately.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString(const char* szText);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
};

class CSoundManager {
public:
    void PlaySound(const CExoString& sSound, int32_t nChannel);
};

class CGuiSaveSlot {
public:
    uint8_t m_pad04[0x288];
    CExoString m_sPath28C;    // 0x28c
    uint8_t m_pad298[0x234];
    CExoString m_sTitle4CC;   // 0x4cc

    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0A(); virtual void V0B();
    virtual void V0C(); virtual void V0D(); virtual void V0E(); virtual void V0F();
    virtual void V10(); virtual void V11();
    virtual int32_t IsValidSlot(); // +0x48 (index 18)
};

class CGuiSaveList {
public:
    uint8_t m_data[0x1900];
    CGuiSaveSlot* GetSelectedSlot();
};

class CGuiButton {
public:
    uint8_t m_data[0x2c4];
    void RegisterCallback(int32_t nEventId, void* pTarget, void (*pfnCallback)());
};

class CGuiConfirmDialog {
public:
    uint8_t m_pad00[0x2c4];
    CGuiButton m_btnOk;       // 0x2c4

    void SetMessageStrRef(int32_t nStrRef);
    void SetSingleButtonMode(int32_t bSingle);
};

class CGuiManager {
public:
    uint8_t m_pad00[0x88];
    int32_t m_nInGame;        // 0x88

    void OpenPanel(int32_t nPanelId, int32_t nFlag);
    CGuiConfirmDialog* FindPanel(int32_t nPanelId);
};

class CPlayerObj {
public:
    int32_t HasFlag(int32_t nFlag);
};

class CRulesManager {
public:
    CPlayerObj* GetPlayer();
};

class CGameApp {
public:
    uint8_t m_pad00[0xa0];
    CRulesManager* m_pRules;      // 0xa0
    uint8_t m_padA4[0x10];
    CGuiManager* m_pGuiManager;   // 0xb4
};

class CSaveManager {
public:
    int32_t IsSaveCorrupt(CExoString* pPath);
};

class CTokenManager {
public:
    void SetToken(int32_t nIndex, CExoString* pValue);
};

class CStringSystem {
public:
    uint8_t m_pad00[0x10];
    CTokenManager* m_pTokens;
};

extern CSoundManager* g_pSoundManager;
extern CSaveManager* g_pSaveManager;
extern CGameApp* g_pGameApp;
extern CStringSystem* g_pStringSystem;
extern int32_t g_EventSentinel;

extern void OnCorruptOkClick();
extern void OnCorruptOkHover();
extern void OnConfirmLoadClick();
extern void OnConfirmLoadKey();
extern void OnConfirmLoadHover();

class CGuiSaveLoadPanel {
public:
    uint8_t m_pad00[0xd4];
    CGuiSaveList m_lstSaves;      // 0x00d4..0x19d3
    uint8_t m_btnLoad[0x10e0];    // 0x19d4..0x2ab3
    CExoString m_sSelectedTitle;  // 0x2ab4..0x2abf
    CExoString m_sSelectedPath;   // 0x2ac0..0x2acb

    void ExecuteLoad(CGuiSaveSlot* pSlot, uint32_t nEventId);
    void OnButtonEvent(void* pControl, uint32_t nEventId);
};

void CGuiSaveLoadPanel::OnButtonEvent(void* pControl, uint32_t nEventId) {
    if (nEventId != 1 && nEventId != (uint32_t)&g_EventSentinel) {
        return;
    }

    g_pSoundManager->PlaySound("gui_click", -1);

    CGuiSaveSlot* pSlot = (CGuiSaveSlot*)pControl;
    if (pControl == (void*)m_btnLoad) {
        pSlot = m_lstSaves.GetSelectedSlot();
    }

    if (pSlot == 0 || !pSlot->IsValidSlot()) {
        return;
    }

    m_sSelectedTitle = pSlot->m_sTitle4CC;
    m_sSelectedPath = pSlot->m_sPath28C;

    if (g_pSaveManager->IsSaveCorrupt(&m_sSelectedPath)) {
        g_pGameApp->m_pGuiManager->OpenPanel(7, 0);
        CGuiConfirmDialog* pDlg = g_pGameApp->m_pGuiManager->FindPanel(7);
        pDlg->SetMessageStrRef(0x1fe64);
        pDlg->SetSingleButtonMode(1);
        pDlg->m_btnOk.RegisterCallback(5, this, OnCorruptOkClick);
        pDlg->m_btnOk.RegisterCallback(0x29, this, OnCorruptOkHover);
        return;
    }

    CPlayerObj* pPlayer = g_pGameApp->m_pRules->GetPlayer();
    int32_t bCanConfirm = (pPlayer != 0 && !pPlayer->HasFlag(8) && !pPlayer->HasFlag(9));

    if (g_pGameApp->m_pGuiManager->m_nInGame != 0 && bCanConfirm) {
        g_pGameApp->m_pGuiManager->OpenPanel(7, 0);
        CGuiConfirmDialog* pDlg = g_pGameApp->m_pGuiManager->FindPanel(7);
        g_pStringSystem->m_pTokens->SetToken(0, &pSlot->m_sPath28C);
        pDlg->SetMessageStrRef(0x76);
        pDlg->m_btnOk.RegisterCallback(5, this, OnConfirmLoadClick);
        pDlg->m_btnOk.RegisterCallback(9, this, OnConfirmLoadKey);
        pDlg->m_btnOk.RegisterCallback(0x29, this, OnConfirmLoadHover);
        return;
    }

    ExecuteLoad(pSlot, nEventId);
}
