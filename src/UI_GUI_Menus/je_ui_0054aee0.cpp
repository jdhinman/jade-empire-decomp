// Function: je_ui_0054aee0
// Address:  0x0054aee0 (2769 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:04:13.036Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054aee0
/*
 * Notes:
 * CGuiPanelCustomStats::CGuiPanelCustomStats(void* pParent) (0x0054AEE0, 2,769 bytes, UI_GUI_Menus.cpp) constructs and initializes the character-creation Custom Attributes ("Custom Stats") GUI panel in Jade Empire: Special Edition.
 * 
 * Class layout & parameters:
 * - Inherits from CGuiPanelBase (size 0xD4, constructed with pParent, holding m_Rect at +0x04 and m_pGuiProvider at +0x28).
 * - Embeds 28 child GUI controls with non-trivial constructors and destructors spanning offsets +0x00D8 through +0x41C8: 16 CGuiLabel members (size 0x1F0 each: title, instructions, Body/Mind/Spirit/Health/Focus/Chi labels and scores, Available and AvailPoints), 1 CGuiListBox (m_lbStatDesc at +0x04B8, size 0x54C), 8 CGuiButton controls (size 0x2C4 each: Accept, Back, Help, Body, Mind, Spirit, ArrowLeft, ArrowRight), and 3 CGuiProgressBar gauges (size 0x22C each: m_pbBody at +0x31DC, m_pbMind at +0x3408, m_pbSpirit at +0x3634).
 * - Initializes m_nStateD4 (+0x00D4) = 0, m_nUnspentPoints (+0x41C8) = 4, m_sHelpTitle (+0x41CC, CExoString), and m_nState41d8 (+0x41D8) = 0.
 * 
 * Algorithm & side effects:
 * 1. Looks up TLK string 0x927 via g_pClientApp->m_pTlkMgr->GetString(0x927, 1, 0) into m_sHelpTitle and loads the "lti_customstats" layout resource.
 * 2. Binds all 28 named controls (ButtonAccept/Back/Help, ArrowLeft/Right, lTitle, lInstructions, lbStatDesc, lBody/Health/Mind/Focus/Spirit/Chi and their *Score pairs, bBody/Mind/Spirit, pbBody/Mind/Spirit, lAvailable, lAvailPoints) with bRequired = 1.
 * 3. Configures control flag bitmasks at CGuiControlBase+0x38 and progress-bar flags at +0x1DC (clearing bit 0x20 on all three gauges, setting gauge flags (flags & ~0x38) | 4, setting stat buttons (flags & ~0x14) | 0x28, and clearing bit 0x10 on ArrowLeft/ArrowRight).
 * 4. Registers button click/confirm/hover callbacks (events 0x05, 0x29, 0x1D) and panel-level navigation/action handlers (events 0x22, 0x25, 0x06, 0x2E, 0x2F, 0x12, 0x16, 0x1A, 0x0E).
 * 5. Calls RefreshLayout(), InitStats(), UpdateStatDisplay(), sets focus to m_btnBody, attaches the panel to GUI overlay ID 0x5F (creating it if absent), applies m_Rect via SetPanelRect(&rc), and runs FinalizePanel().
 * 
 * Compiler codegen notes:
 * - Compiled with MSVC 7.1 (/O2 /EHsc, no /GS) with 59 EH states (0x00..0x3A) tracking every embedded control and temporary CExoString; hoisting m_nFlags and SetFlags/ClearFlag10 into CGuiControlBase reproduces exact ebp/edi callee-saved coloring (&m_btnAccept in ebp, &m_btnBody in edi, &m_btnMind in ebp) and flag-update scheduling across all 728 instructions.
 */

struct CExoString
{
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    CExoString(const char* pStr);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
};

struct CResRef
{
    int m_nData[4];

    CResRef(const char* pStr);
};

struct CGuiRect
{
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

struct CTlkManager
{
    CExoString GetString(unsigned int nStrRef, int bFlag1, int bFlag2);
};

struct CClientApp
{
    int m_pad00[47];
    CTlkManager* m_pTlkMgr; // +0xbc
};

extern CClientApp* g_pClientApp;

struct CGuiOverlay
{
    void AttachPanel(void* pPanel);
};

struct CGuiManager
{
    CGuiOverlay* FindOverlay(int nId);
    void CreateOverlay(int nId, int nArg);
};

struct CGuiManagerProvider
{
    virtual CGuiManager* GetGuiManager(); // +0x00
};

struct CGuiControlBase
{
    int m_pad00[14];       // +0x00..+0x38
    unsigned int m_nFlags; // +0x38

    void RegisterEvent(int nEvent, void* pTarget, void* pCallback);
    void SetFlags(unsigned int nClear, unsigned int nSet) { m_nFlags = (m_nFlags & ~nClear) | nSet; }
    void ClearFlag10() { m_nFlags &= ~0x10; }
};

struct CGuiLabel : public CGuiControlBase
{
    int m_pad3c[109]; // +0x3c..+0x1f0 (0x1f0 bytes)

    CGuiLabel();
    ~CGuiLabel();
};

struct CGuiListBox : public CGuiControlBase
{
    int m_pad3c[324]; // +0x3c..+0x54c (0x54c bytes)

    CGuiListBox();
    ~CGuiListBox();
};

struct CGuiButton : public CGuiControlBase
{
    int m_pad3c[162];      // +0x3c..+0x2c4 (0x2c4 bytes)

    CGuiButton();
    ~CGuiButton();
};

struct CGuiProgressBar : public CGuiControlBase
{
    int m_pad3c[104];         // +0x3c..+0x1dc
    unsigned int m_nBarFlags; // +0x1dc
    int m_pad1e0[19];         // +0x1e0..+0x22c (0x22c bytes)

    CGuiProgressBar();
    ~CGuiProgressBar();
};

class CGuiPanelBase
{
public:
    virtual void VStub00();

    CGuiRect m_Rect;                      // +0x04..+0x14
    int m_pad14[5];                       // +0x14..+0x28
    CGuiManagerProvider* m_pGuiProvider;  // +0x28
    int m_pad2c[42];                      // +0x2c..+0xd4 (0xd4 bytes)

    CGuiPanelBase(void* pParent);
    ~CGuiPanelBase();

    void LoadLayout(const CResRef& resRef);
    void BindControl(void* pControl, const CExoString& sName, int bRequired);
    void RegisterPanelEvent(int nEvent, void* pTarget, void* pCallback);
    void RefreshLayout();
    void SetFocusedControl(void* pControl, int bFlag);
    void SetPanelRect(const CGuiRect* pRect);
};

extern void OnCustomStatsAccept();
extern void OnCustomStatsHover();
extern void OnCustomStatsBack();
extern void OnCustomStatsHelp();
extern void OnCustomStatsEvent22();
extern void OnCustomStatsEvent2E();
extern void OnCustomStatsEvent2F();
extern void OnCustomStatsArrow();
extern void OnCustomStatsEvent12();
extern void OnCustomStatsEvent16();
extern void OnCustomStatsEvent1A();
extern void OnCustomStatsEvent0E();

class CGuiPanelCustomStats : public CGuiPanelBase
{
public:
    int m_nStateD4;                 // +0x00d4
    CGuiLabel m_lblTitle;           // +0x00d8
    CGuiLabel m_lblInstructions;    // +0x02c8
    CGuiListBox m_lbStatDesc;       // +0x04b8
    CGuiLabel m_lblBody;            // +0x0a04
    CGuiLabel m_lblBodyScore;       // +0x0bf4
    CGuiLabel m_lblHealth;          // +0x0de4
    CGuiLabel m_lblHealthScore;     // +0x0fd4
    CGuiLabel m_lblMind;            // +0x11c4
    CGuiLabel m_lblMindScore;       // +0x13b4
    CGuiLabel m_lblFocus;           // +0x15a4
    CGuiLabel m_lblFocusScore;      // +0x1794
    CGuiLabel m_lblSpirit;          // +0x1984
    CGuiLabel m_lblSpiritScore;     // +0x1b74
    CGuiLabel m_lblChi;             // +0x1d64
    CGuiLabel m_lblChiScore;        // +0x1f54
    CGuiButton m_btnAccept;         // +0x2144
    CGuiButton m_btnBack;           // +0x2408
    CGuiButton m_btnHelp;           // +0x26cc
    CGuiButton m_btnBody;           // +0x2990
    CGuiButton m_btnMind;           // +0x2c54
    CGuiButton m_btnSpirit;         // +0x2f18
    CGuiProgressBar m_pbBody;       // +0x31dc
    CGuiProgressBar m_pbMind;       // +0x3408
    CGuiProgressBar m_pbSpirit;     // +0x3634
    CGuiLabel m_lblAvailable;       // +0x3860
    CGuiLabel m_lblAvailPoints;     // +0x3a50
    CGuiButton m_btnArrowLeft;      // +0x3c40
    CGuiButton m_btnArrowRight;     // +0x3f04
    int m_nUnspentPoints;           // +0x41c8
    CExoString m_sHelpTitle;        // +0x41cc
    int m_nState41d8;               // +0x41d8

    CGuiPanelCustomStats(void* pParent);
    void InitStats();
    void UpdateStatDisplay();
    void FinalizePanel();
};

CGuiPanelCustomStats::CGuiPanelCustomStats(void* pParent)
    : CGuiPanelBase(pParent)
    , m_nStateD4(0)
    , m_nUnspentPoints(4)
    , m_nState41d8(0)
{
    CTlkManager* pTlk = g_pClientApp->m_pTlkMgr;
    m_sHelpTitle = pTlk->GetString(0x927, 1, 0);

    LoadLayout("lti_customstats");

    BindControl(&m_btnAccept, "ButtonAccept", 1);
    BindControl(&m_btnBack, "ButtonBack", 1);
    BindControl(&m_btnHelp, "ButtonHelp", 1);
    BindControl(&m_btnArrowLeft, "ArrowLeft", 1);
    BindControl(&m_btnArrowRight, "ArrowRight", 1);

    m_btnAccept.RegisterEvent(5, this, (void*)&OnCustomStatsAccept);
    m_btnAccept.RegisterEvent(0x29, this, (void*)&OnCustomStatsAccept);
    m_btnAccept.RegisterEvent(0x1d, this, (void*)&OnCustomStatsHover);

    m_btnBack.RegisterEvent(5, this, (void*)&OnCustomStatsBack);
    m_btnBack.RegisterEvent(0x29, this, (void*)&OnCustomStatsBack);
    m_btnBack.RegisterEvent(0x1d, this, (void*)&OnCustomStatsHover);

    m_btnHelp.RegisterEvent(5, this, (void*)&OnCustomStatsHelp);
    m_btnHelp.RegisterEvent(0x29, this, (void*)&OnCustomStatsHelp);
    m_btnHelp.RegisterEvent(0x1d, this, (void*)&OnCustomStatsHover);

    BindControl(&m_lblTitle, "lTitle", 1);
    BindControl(&m_lblInstructions, "lInstructions", 1);
    BindControl(&m_lbStatDesc, "lbStatDesc", 1);
    BindControl(&m_lblBody, "lBody", 1);
    BindControl(&m_lblBodyScore, "lBodyScore", 1);
    BindControl(&m_lblHealth, "lHealth", 1);
    BindControl(&m_lblHealthScore, "lHealthScore", 1);
    BindControl(&m_lblMind, "lMind", 1);
    BindControl(&m_lblMindScore, "lMindScore", 1);
    BindControl(&m_lblFocus, "lFocus", 1);
    BindControl(&m_lblFocusScore, "lFocusScore", 1);
    BindControl(&m_lblSpirit, "lSpirit", 1);
    BindControl(&m_lblSpiritScore, "lSpiritScore", 1);
    BindControl(&m_lblChi, "lChi", 1);
    BindControl(&m_lblChiScore, "lChiScore", 1);
    BindControl(&m_btnBody, "bBody", 1);
    BindControl(&m_btnMind, "bMind", 1);
    BindControl(&m_btnSpirit, "bSpirit", 1);
    BindControl(&m_pbBody, "pbBody", 1);
    BindControl(&m_pbMind, "pbMind", 1);
    BindControl(&m_pbSpirit, "pbSpirit", 1);

    m_pbBody.m_nBarFlags &= ~0x20;
    m_pbMind.m_nBarFlags &= ~0x20;
    m_pbSpirit.m_nBarFlags &= ~0x20;

    BindControl(&m_lblAvailable, "lAvailable", 1);
    BindControl(&m_lblAvailPoints, "lAvailPoints", 1);

    m_pbBody.SetFlags(0x38, 4);
    m_pbMind.SetFlags(0x38, 4);
    m_pbSpirit.SetFlags(0x38, 4);

    RegisterPanelEvent(0x22, this, (void*)&OnCustomStatsEvent22);
    RegisterPanelEvent(0x25, this, (void*)&OnCustomStatsBack);
    RegisterPanelEvent(6, this, (void*)&OnCustomStatsBack);
    RegisterPanelEvent(0x2e, this, (void*)&OnCustomStatsEvent2E);
    RegisterPanelEvent(0x2f, this, (void*)&OnCustomStatsEvent2F);

    m_btnBody.SetFlags(0x14, 0x28);
    m_btnMind.SetFlags(0x14, 0x28);
    m_btnSpirit.SetFlags(0x14, 0x28);

    m_btnArrowLeft.ClearFlag10();
    m_btnArrowLeft.RegisterEvent(0x29, this, (void*)&OnCustomStatsArrow);

    m_btnArrowRight.ClearFlag10();
    m_btnArrowRight.RegisterEvent(0x29, this, (void*)&OnCustomStatsArrow);

    RegisterPanelEvent(0x12, this, (void*)&OnCustomStatsEvent12);
    RegisterPanelEvent(0x16, this, (void*)&OnCustomStatsEvent16);

    m_btnBody.RegisterEvent(0x1d, this, (void*)&OnCustomStatsHover);
    m_btnMind.RegisterEvent(0x1d, this, (void*)&OnCustomStatsHover);
    m_btnSpirit.RegisterEvent(0x1d, this, (void*)&OnCustomStatsHover);

    RegisterPanelEvent(0x1a, this, (void*)&OnCustomStatsEvent1A);
    RegisterPanelEvent(0xe, this, (void*)&OnCustomStatsEvent0E);

    RefreshLayout();
    InitStats();
    UpdateStatDisplay();
    SetFocusedControl(&m_btnBody, 0);

    CGuiManager* pMgr1 = m_pGuiProvider->GetGuiManager();
    CGuiOverlay* pOverlay = pMgr1->FindOverlay(0x5f);
    if (pOverlay == 0)
    {
        m_pGuiProvider->GetGuiManager()->CreateOverlay(0x5f, 0);
        CGuiManager* pMgr2 = m_pGuiProvider->GetGuiManager();
        pOverlay = pMgr2->FindOverlay(0x5f);
    }
    pOverlay->AttachPanel(this);

    CGuiRect rc = m_Rect;
    SetPanelRect(&rc);
    FinalizePanel();
}
