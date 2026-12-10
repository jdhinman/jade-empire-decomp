// Function: je_crt_00559630
// Address:  0x00559630 (1879 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:27:00.878Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00559630
/*
 * Notes:
 * CGUILoadGamePanel::CGUILoadGamePanel (0x00559630, 1,879 bytes, UI/Load-Game Panel subsystem) constructs and initializes the Load Game menu panel (layout resource "lti_mainload") for both the main-menu and in-game pause contexts.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (CGUILoadGamePanel, deriving from CGUIPanelBase of size 0xd4) receives `CGUIPanelOwner* pOwner` (stored at +0x28 via CGUIPanelBase).
 * - Embedded child controls: two CGUIListBox instances (`m_lstGames` at +0xd4 with item count at +0x5c4/+0x4f0, `m_lstPlots` at +0x620, size 0x54c each), nine CGUILabel controls (`m_lblHeaderA`..`m_lblPicture` at +0xb6c..+0x151c, `m_lblNoGames`/`m_lblLegend`/`m_lblMain` at +0x24e4..+0x28c4, size 0x1f0 each, image surface at +0xf0), five CGUIButton controls (`m_btnReverse` at +0x170c, `m_btnLoad` at +0x19d4, `m_btnBack` at +0x1c98, `m_btnDelete` at +0x1f5c, `m_btnMaster` at +0x2220, size 0x2c4 each, flags at +0x38, fade color at +0x54), `m_nSelectedSlot` at +0x19d0, two 12-byte CExoString fields (`m_sSaveFolder` at +0x2ab4, `m_sSelectedName` at +0x2ac0), `m_bInitialized` (+0x2ad0), `m_bPendingRefresh` (+0x2ad1), `m_nSortMode` (+0x2ad4, initialized to 2), `m_fTransitionTime` (+0x2ad8, initialized to 0.5f), and `m_bDeleting` (+0x2adc).
 * 
 * Algorithm & Side Effects:
 * 1. Constructs base panel and all 18 embedded child controls/strings under MSVC C++ EH (30 unwind states 0..0x1e), initializes panel state fields, and loads layout "lti_mainload".
 * 2. When not in-game (`m_pOwner->GetGuiManager()->m_bInGame == 0`), binds "TitleLabel" and starts a 0.5s background panel fade on panel ID 0x6a.
 * 3. Selects back-button callback `OnBackToMain` if panel 0x40 exists or out-of-game, otherwise `OnBackToPause`.
 * 4. Binds listboxes ("ListboxPlots", "ListboxGames"), preview ("LabelPicture"), and buttons ("ButtonLoad", "ButtonBack", "RevButton", "ButtonDelete", "ButtonMaster"), registering click/activate (5, 0x29) and focus (0x1d, 0x1e) callbacks; if in-game, updates Back button text to StrRef 0x1c236; hides `m_btnMaster` by clearing bit 1 (`~2`).
 * 5. Enables listbox auto-select, registers panel callbacks (0x19, 0xd, 0x25, 6, 0x2e, 0x2f), binds remaining labels ("LabelNoGames", "Llegend", "Lmai"), and calls `FinalizeLayout()`.
 * 6. In normal mode (`!g_bKioskMode`), calls `PopulateGameList(&m_lstGames, 0)`; in kiosk mode, binds texture "kioskload" to `m_lblPicture`.
 * 7. If no saves were populated (`m_lstGames.m_nItemCount <= 0`), dims and disables `m_btnDelete` and `m_btnLoad` (`(flags & ~0x38) | 0x4` with 0.3 alpha fade) and sets default focus to `m_btnBack`; otherwise focuses `m_btnLoad`. Clears `m_bPendingRefresh` and calls `RefreshDisplay()`.
 * 
 * Compiler Codegen Notes:
 * Scoped named `CResRef` (16 bytes using `unsigned long[4]` to avoid `/GS` buffer checks) and `CExoString` (12 bytes) locals reuse a single stack slot `[esp+0x14]` (`sub esp, 0x14`) while generating `lea reg, [esp+0x18]` argument pushes and reusing the dead `pOwner` slot `[esp+0x34]` for `pBackCallback`. Inline `CGUIButton::SetVisible`/`SetDisabledFlags` methods keep `&m_btnBack`, `&m_btnDelete`, and `&m_btnMaster` in `ebx`, `ebp`, and `edi`.
 */

struct CExoString {
    char* m_sString;
    unsigned long m_nBufferLength;
    unsigned long m_nStringLength;

    CExoString();
    CExoString(const char* szStr);
    ~CExoString();
};

struct CResRef {
    unsigned long m_nData[4];

    CResRef(const char* szName);
};

struct CGUIAnimColor {
    int m_nDummy;
    void StartFade(float fA, float fB, float fC, float fD, int nE, int nF);
};

struct CGUIImageSurface {
    int m_nDummy;
    void SetTexture(const CResRef& rResRef, int bFlag);
};

struct CGUILabel {
    unsigned char m_pad00[0xf0];
    CGUIImageSurface m_imgSurface;      // +0xf0
    unsigned char m_padF4[0xfc];        // total 0x1f0

    CGUILabel();
    ~CGUILabel();
    void SetTextByStrRef(int nStrRef);
};

struct CGUIButtonState {
    unsigned char m_pad00[0x28c];
    CGUILabel m_lblText;                // +0x28c
};

struct CGUIButton {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual CGUIButtonState* GetButtonState(); // +0x48

    unsigned char m_pad04[0x34];
    unsigned long m_nFlags;             // +0x38
    unsigned char m_pad3C[0x18];
    CGUIAnimColor m_animColor;          // +0x54
    unsigned char m_pad58[0x26c];       // total 0x2c4

    CGUIButton();
    ~CGUIButton();
    void SetCallback(int nEvent, void* pTarget, void (*pfnCallback)(void*, void*));

    void SetVisible(int bVis) {
        if (bVis) {
            m_nFlags |= 2;
        } else {
            m_nFlags &= ~2;
        }
    }
    void SetDisabledFlags() {
        m_nFlags = (m_nFlags & ~0x38) | 0x4;
    }
};

struct CGUIListBox {
    unsigned char m_pad00[0x4f0];
    int m_nItemCount;                   // +0x4f0
    unsigned char m_pad4F4[0x58];       // total 0x54c

    CGUIListBox();
    ~CGUIListBox();
    void SetAutoSelect(int bEnable);
};

struct CGUIPanelBase;

struct CGUIManager {
    unsigned char m_pad00[0x88];
    int m_bInGame;                      // +0x88

    CGUIPanelBase* GetPanel(int nPanelId);
};

struct CGUIPanelOwner {
    virtual CGUIManager* GetGuiManager(); // +0x00
};

struct CGameEngine {
    unsigned char m_pad00[0xb4];
    CGUIManager* m_pGuiMgr;             // +0xb4
};

extern CGameEngine* g_pGameEngine;
extern int g_bKioskMode;

struct CGUIPanelBase {
    virtual ~CGUIPanelBase();

    unsigned char m_pad04[0x24];
    CGUIPanelOwner* m_pOwner;           // +0x28
    unsigned char m_pad2C[0x54];
    CGUIAnimColor m_animColor;          // +0x80
    unsigned char m_pad84[0x50];        // total 0xd4

    CGUIPanelBase(CGUIPanelOwner* pOwner);
    void LoadLayout(const CResRef& rResRef);
    void BindControl(void* pControl, const CExoString& sName, int bRequired);
    void SetPanelCallback(int nEvent, void* pTarget, void (*pfnCallback)(void*, void*));
    void FinalizeLayout();
    void SetDefaultFocus(void* pControl, int bFlag);
};

struct CGUILoadGamePanel : public CGUIPanelBase {
    CGUIListBox m_lstGames;             // +0xd4
    CGUIListBox m_lstPlots;             // +0x620
    CGUILabel m_lblHeaderA;             // +0xb6c
    CGUILabel m_lblHeaderB;             // +0xd5c
    CGUILabel m_lblTitle;               // +0xf4c
    CGUILabel m_lblInfoA;               // +0x113c
    CGUILabel m_lblInfoB;               // +0x132c
    CGUILabel m_lblPicture;             // +0x151c
    CGUIButton m_btnReverse;            // +0x170c
    int m_nSelectedSlot;                // +0x19d0
    CGUIButton m_btnLoad;               // +0x19d4
    CGUIButton m_btnBack;               // +0x1c98
    CGUIButton m_btnDelete;             // +0x1f5c
    CGUIButton m_btnMaster;             // +0x2220
    CGUILabel m_lblNoGames;             // +0x24e4
    CGUILabel m_lblLegend;              // +0x26d4
    CGUILabel m_lblMain;                // +0x28c4
    CExoString m_sSaveFolder;           // +0x2ab4
    CExoString m_sSelectedName;         // +0x2ac0
    unsigned char m_pad2ACC[0x04];
    unsigned char m_bInitialized;       // +0x2ad0
    unsigned char m_bPendingRefresh;    // +0x2ad1
    unsigned char m_pad2AD2[0x02];
    int m_nSortMode;                    // +0x2ad4
    float m_fTransitionTime;            // +0x2ad8
    unsigned char m_bDeleting;          // +0x2adc

    static void OnLoadClicked(void*, void*);
    static void OnBackToMain(void*, void*);
    static void OnBackToPause(void*, void*);
    static void OnFocusIn(void*, void*);
    static void OnFocusOut(void*, void*);
    static void OnReverseClicked(void*, void*);
    static void OnDeleteClicked(void*, void*);
    static void OnMasterClicked(void*, void*);
    static void OnPanelEvent19(void*, void*);
    static void OnPanelEvent0D(void*, void*);
    static void OnPanelEvent2E(void*, void*);
    static void OnPanelEvent2F(void*, void*);

    void PopulateGameList(CGUIListBox* pList, int bFlag);
    void RefreshDisplay();

    CGUILoadGamePanel(CGUIPanelOwner* pOwner);
};

CGUILoadGamePanel::CGUILoadGamePanel(CGUIPanelOwner* pOwner)
    : CGUIPanelBase(pOwner)
{
    m_nSortMode = 2;
    m_bInitialized = 1;
    m_fTransitionTime = 0.5f;
    m_nSelectedSlot = 0;
    m_bDeleting = 0;

    {
        CResRef resLayout("lti_mainload");
        LoadLayout(resLayout);
    }

    int bInGame = m_pOwner->GetGuiManager()->m_bInGame;
    if (!bInGame) {
        {
            CExoString sName("TitleLabel");
            BindControl(&m_lblTitle, sName, 1);
        }
        CGUIManager* pMgr = m_pOwner->GetGuiManager();
        CGUIPanelBase* pBgPanel = pMgr->GetPanel(0x6a);
        pBgPanel->m_animColor.StartFade(0.0f, 1.0f, 0.05f, 0.5f, 0, 1);
    }

    {
        CExoString sName("ListboxPlots");
        BindControl(&m_lstPlots, sName, 1);
    }
    {
        CExoString sName("ListboxGames");
        BindControl(&m_lstGames, sName, 1);
    }
    {
        CExoString sName("LabelPicture");
        BindControl(&m_lblPicture, sName, 1);
    }

    void (*pBackCallback)(void*, void*);
    CGUIManager* pMgr2 = m_pOwner->GetGuiManager();
    if (pMgr2->GetPanel(0x40) || !m_pOwner->GetGuiManager()->m_bInGame) {
        pBackCallback = OnBackToMain;
    } else {
        pBackCallback = OnBackToPause;
    }

    {
        CExoString sName("ButtonLoad");
        BindControl(&m_btnLoad, sName, 1);
    }
    m_btnLoad.SetCallback(5, this, OnLoadClicked);
    m_btnLoad.SetCallback(0x29, this, OnLoadClicked);
    m_btnLoad.SetCallback(0x1d, this, OnFocusIn);
    m_btnLoad.SetCallback(0x1e, this, OnFocusOut);

    {
        CExoString sName("ButtonBack");
        BindControl(&m_btnBack, sName, 1);
    }
    CGUIManager* pGui = g_pGameEngine->m_pGuiMgr;
    if (pGui->m_bInGame) {
        CGUIButtonState* pState = m_btnBack.GetButtonState();
        pState->m_lblText.SetTextByStrRef(0x1c236);
    }
    m_btnBack.SetCallback(5, this, pBackCallback);
    m_btnBack.SetCallback(0x29, this, pBackCallback);
    m_btnBack.SetCallback(0x1d, this, OnFocusIn);
    m_btnBack.SetCallback(0x1e, this, OnFocusOut);

    {
        CExoString sName("RevButton");
        BindControl(&m_btnReverse, sName, 1);
    }
    m_btnReverse.SetCallback(5, this, OnReverseClicked);
    m_btnReverse.SetCallback(0x29, this, OnReverseClicked);
    m_btnReverse.SetCallback(0x1d, this, OnFocusIn);
    m_btnReverse.SetCallback(0x1e, this, OnFocusOut);

    {
        CExoString sName("ButtonDelete");
        BindControl(&m_btnDelete, sName, 1);
    }
    m_btnDelete.SetCallback(5, this, OnDeleteClicked);
    m_btnDelete.SetCallback(0x29, this, OnDeleteClicked);
    m_btnDelete.SetCallback(0x1d, this, OnFocusIn);
    m_btnDelete.SetCallback(0x1e, this, OnFocusOut);

    {
        CExoString sName("ButtonMaster");
        BindControl(&m_btnMaster, sName, 1);
    }
    m_btnMaster.SetCallback(5, this, OnMasterClicked);
    m_btnMaster.SetCallback(0x29, this, OnMasterClicked);
    m_btnMaster.SetCallback(0x1d, this, OnFocusIn);
    m_btnMaster.SetCallback(0x1e, this, OnFocusOut);
    m_btnMaster.SetVisible(0);

    m_lstGames.SetAutoSelect(1);
    SetPanelCallback(0x19, this, OnPanelEvent19);
    SetPanelCallback(0xd, this, OnPanelEvent0D);
    SetPanelCallback(0x25, this, pBackCallback);
    SetPanelCallback(6, this, pBackCallback);
    SetPanelCallback(0x2e, this, OnPanelEvent2E);
    SetPanelCallback(0x2f, this, OnPanelEvent2F);

    {
        CExoString sName("LabelNoGames");
        BindControl(&m_lblNoGames, sName, 1);
    }
    {
        CExoString sName("Llegend");
        BindControl(&m_lblLegend, sName, 1);
    }
    {
        CExoString sName("Lmai");
        BindControl(&m_lblMain, sName, 1);
    }

    FinalizeLayout();

    if (!g_bKioskMode) {
        PopulateGameList(&m_lstGames, 0);
    } else {
        CResRef resKiosk("kioskload");
        m_lblPicture.m_imgSurface.SetTexture(resKiosk, 0);
    }

    if (m_lstGames.m_nItemCount <= 0) {
        m_btnDelete.m_animColor.StartFade(1.0f, 0.3f, 0.05f, 1.0f, 0, 1);
        m_btnDelete.SetDisabledFlags();
        m_btnLoad.m_animColor.StartFade(1.0f, 0.3f, 0.05f, 1.0f, 0, 1);
        m_btnLoad.SetDisabledFlags();
        SetDefaultFocus(&m_btnBack, 0);
    } else {
        SetDefaultFocus(&m_btnLoad, 0);
    }

    m_bPendingRefresh = 0;
    RefreshDisplay();
}
