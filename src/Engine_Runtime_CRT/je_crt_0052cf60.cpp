// Function: je_crt_0052cf60
// Address:  0x0052cf60 (824 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:30:14.574Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052cf60
/*
 * Notes:
 * CPanelInGameLoop::CreatePanel() (VA 0x0052cf60, 824 bytes, Engine_Runtime_CRT.cpp / BioWare GUI subsystem) initializes the in-game pause/menu tab bar panel from layout resource "lti_ingametabs" (called from 0x0052d2a0). ABI & Register Mapping: __thiscall member receiving CPanelInGameLoop* this in ECX (saved in ESI), 0 stack arguments, returning void, with a 0x58-byte stack frame protected by an MSVC /GS security cookie (triggered by char szBuf[32]) and a 4-state fs:0 SEH frame covering temporary CExoString instances and new CGuiButton() allocation/construction. Struct Layouts & Callees: CPanelInGameLoop holds CManagerWarriors* m_pManager (+0x28), int m_nActiveTab (+0xd4), int m_nTabSubState (+0xd8), int m_nTabLockFlag (+0xe0), CGuiPageList m_PageList (+0xfc), CGuiLabel m_LabelTabName (+0x4e8), CGuiLabel m_LabelTitle (+0x6a0), bitfield m_bSubPanelVisible (+0x900 bit 1), and CGuiCollButton m_aButtonColl[9] (+0xb8c, stride 0x2c4). Global table g_aTabInfo[9] (stride 0x30) stores each tab's panel type (+0x00), title StrRef (+0x04), control name (+0x08), normal texture name (+0x14), highlight texture name (+0x20), and dynamically allocated 0x2b4-byte CGuiButton* (+0x2c, with CGuiControl base +0x00..+0x1ef, m_Border at +0xf0, CGuiHilightBase at +0x1f0, and m_HilightBorder at +0x248). For each of the 9 tabs it allocates a CGuiButton, binds it via BindControl (0x0051d3d0), applies normal/highlight border fill textures via CGuiBorder::SetFillTexture (0x00526b70, with CResRef from 0x00656be0), clears flag bit 3 (0x08), binds "ButtonColl1".."ButtonColl9" collision buttons, clears flags 0x10/0x20, and registers mouse-move handler 0x29. After FinalizeLayout (0x00521f30) and SetFocusControl (vtable +0x08), it selects tab 8 in mode 1, auto-selects tab 0 on level-up when unlocked and unlocked in combat, sets title StrRef, calls SetUpJournalPulse (0x0052c550), snapshots panel 0x44 visibility, and closes panel 0x6a. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale: Defining CGuiBorder::SetFillTexture(const CResRef* pResRef, int32_t bForce) (matching sibling CPanelInGameLoop::SetUpJournalPulse at 0x0052c550) alongside an inline overload SetFillTexture(const CResRef& resRef, int32_t bForce) that forwards &resRef preserves implicit CResRef temporary construction before push 0x0 AND causes c2.dll to schedule add ecx, 0xf0 and add ecx, 0x248 immediately before push edx / push eax, achieving a 100% verbatim 240/240 instruction match.
 */

extern "C" int32_t __cdecl sprintf(char* szDst, const char* szFmt, ...);

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nReserved;

    CExoString(const char* szStr);
    ~CExoString();
};

struct CResRef {
    char m_szName[16];

    CResRef(const char* szName);
    CResRef(const CExoString& sName);
};

struct CGuiBorder {
    void SetFillTexture(const CResRef* pResRef, int32_t bForce);
    void SetFillTexture(const CResRef& resRef, int32_t bForce) {
        SetFillTexture(&resRef, bForce);
    }
};

class CGuiControl {
public:
    unsigned char m_pad04[0x34];
    uint32_t m_nFlags;          // +0x38
    unsigned char m_pad3C[0xb4];
    CGuiBorder m_Border;        // +0xf0
    unsigned char m_padF1[0xff];

    CGuiControl();
    virtual ~CGuiControl();
};

struct CGuiHilightBase {
    unsigned char m_data[0x58];
    CGuiHilightBase();
};

class CGuiButton : public CGuiControl {
public:
    CGuiHilightBase m_HilightBase; // +0x1f0
    CGuiBorder m_HilightBorder;    // +0x248
    unsigned char m_pad249[0x6b];

    CGuiButton() : CGuiControl() {}
    virtual ~CGuiButton();
};

struct CGuiCollButton {
    unsigned char m_pad00[0x38];
    uint32_t m_nFlags;          // +0x38
    unsigned char m_pad3C[0x288];

    void SetEnabled(int32_t bVal) { if (bVal) m_nFlags |= 0x10; else m_nFlags &= ~0x10; }
    void SetFocusable(int32_t bVal) { if (bVal) m_nFlags |= 0x20; else m_nFlags &= ~0x20; }
    void RegisterHandler(int32_t nEvent, void* pTarget, void (*pfnHandler)());
};

struct CGuiLabel {
    unsigned char m_pad00[0x1b8];
    void SetStrRef(int32_t nStrRef);
};

struct CGuiTabInfo {
    int32_t m_nPanelType;       // +0x00
    int32_t m_nStrRef;          // +0x04
    CExoString m_sControlName;  // +0x08
    CExoString m_sNormalTex;    // +0x14
    CExoString m_sHighlightTex; // +0x20
    CGuiButton* m_pButton;      // +0x2c
};

extern CGuiTabInfo g_aTabInfo[9];
extern int32_t g_nGameMode;
extern int32_t g_nSavedActiveTab;

struct CCreatureObject {
    unsigned char m_pad00[0x958];
    int32_t m_bHasLevelUp;      // +0x958
    unsigned char m_pad95C[0x8d4];
    int32_t m_nCombatLock;      // +0x1230
};

struct CObjectManager {
    CCreatureObject* GetPlayer();
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CObjectManager* m_pObjectManager; // +0xa0
};

extern CGameApp* g_pGameApp;

struct CGuiPanel {
    int32_t IsVisible(int32_t nParam);
};

struct CGuiManager {
    CGuiPanel* GetPanel(int32_t nPanelId);
    void ClosePanel(int32_t nPanelId, int32_t nParam);
};

class CManagerWarriors {
public:
    virtual CGuiManager* GetGuiManager(); // +0x00
};

struct CGuiPageList {
    int32_t GetCount();
};

extern void OnLeftTrigger();
extern void OnRightTrigger();
extern void OnNavInput();
extern void OnTabButtonMouseMove();

class CPanelInGameLoop {
public:
    unsigned char m_pad04[0x24];
    CManagerWarriors* m_pManager;    // +0x28
    unsigned char m_pad2C[0xa8];
    int32_t m_nActiveTab;            // +0xd4
    int32_t m_nTabSubState;          // +0xd8
    unsigned char m_padDC[0x04];
    int32_t m_nTabLockFlag;          // +0xe0
    unsigned char m_padE4[0x18];
    CGuiPageList m_PageList;         // +0xfc
    unsigned char m_padFD[0x3eb];
    CGuiLabel m_LabelTabName;        // +0x4e8
    CGuiLabel m_LabelTitle;          // +0x6a0
    unsigned char m_pad858[0xa8];
    uint32_t m_bFlagBit0 : 1;        // +0x900
    uint32_t m_bSubPanelVisible : 1;
    unsigned char m_pad904[0x288];
    CGuiCollButton m_aButtonColl[9]; // +0xb8c

    virtual void V00();
    virtual void V01();
    virtual void SetFocusControl(CGuiControl* pCtrl, int32_t nParam); // +0x08

    void LoadLayout(const CResRef& resLayout);
    void BindControl(void* pControl, const CExoString& sName, int32_t nFlag);
    void RegisterHandler(int32_t nEvent, void* pTarget, void (*pfnHandler)());
    void FinalizeLayout();
    void SetUpJournalPulse();
    void CreatePanel();
};

void CPanelInGameLoop::CreatePanel() {
    LoadLayout("lti_ingametabs");
    BindControl(&m_LabelTabName, "LabelTabName", 1);

    RegisterHandler(0x14, this, OnLeftTrigger);
    RegisterHandler(0x18, this, OnRightTrigger);
    RegisterHandler(0x6, this, OnNavInput);
    RegisterHandler(0x7, this, OnNavInput);
    RegisterHandler(0x9, this, OnNavInput);
    RegisterHandler(0x2, this, OnNavInput);

    for (int32_t i = 0; i < 9; i++) {
        g_aTabInfo[i].m_pButton = new CGuiButton();
        BindControl(g_aTabInfo[i].m_pButton, g_aTabInfo[i].m_sControlName, 1);
        g_aTabInfo[i].m_pButton->m_Border.SetFillTexture(g_aTabInfo[i].m_sNormalTex, 0);
        g_aTabInfo[i].m_pButton->m_HilightBorder.SetFillTexture(g_aTabInfo[i].m_sHighlightTex, 0);
        g_aTabInfo[i].m_pButton->m_nFlags &= ~8;

        char szBuf[32];
        sprintf(szBuf, "ButtonColl%i", i + 1);
        BindControl(&m_aButtonColl[i], szBuf, 1);
        m_aButtonColl[i].SetEnabled(0);
        m_aButtonColl[i].SetFocusable(0);
        m_aButtonColl[i].RegisterHandler(0x29, this, OnTabButtonMouseMove);
    }

    FinalizeLayout();
    SetFocusControl(g_aTabInfo[0].m_pButton, 0);

    if (g_nGameMode == 1) {
        m_nActiveTab = 8;
        g_nSavedActiveTab = 8;
    } else {
        CCreatureObject* pPlayer = g_pGameApp->m_pObjectManager->GetPlayer();
        int32_t bHasLevelUp = pPlayer->m_bHasLevelUp;
        int32_t nCombatLock = pPlayer->m_nCombatLock;
        int32_t bEmpty = (m_PageList.GetCount() <= 0);
        int32_t bCanAutoSelect = (bEmpty & (nCombatLock == 0) & bHasLevelUp) & 1;
        if (bCanAutoSelect & (m_nTabLockFlag == 0)) {
            m_nActiveTab = 0;
            g_nSavedActiveTab = 0;
        } else {
            m_nActiveTab = g_nSavedActiveTab;
        }
    }

    m_nTabSubState = 0;
    m_LabelTitle.SetStrRef(g_aTabInfo[g_nSavedActiveTab].m_nStrRef);
    SetUpJournalPulse();

    CGuiManager* pMgr = m_pManager->GetGuiManager();
    if (pMgr->GetPanel(0x44)) {
        CGuiManager* pMgr2 = m_pManager->GetGuiManager();
        m_bSubPanelVisible = pMgr2->GetPanel(0x44)->IsVisible(1);
    }

    m_pManager->GetGuiManager()->ClosePanel(0x6a, 0);
}
