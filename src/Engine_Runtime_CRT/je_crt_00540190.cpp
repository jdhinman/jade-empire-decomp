// Function: je_crt_00540190
// Address:  0x00540190 (2398 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:54:20.012Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00540190
/*
 * Notes:
 * CPanelCharSummary::CPanelCharSummary(CGuiParent* pParent) constructs the Character Creation Summary GUI panel ("lti_char_sum") in Jade Empire's Aurora UI subsystem.
 * 
 * Object layout and embedded controls (total size >= 0x4570):
 * - Base CGuiPanelBase (0xd4 bytes, with m_pParent at +0x28).
 * - 32 embedded GUI controls with full SEH unwind coverage (states 0..0x1f): 18 CGuiLabel controls (+0xd4..+0x21c4, 0x1f0 each) for title, name, Body/Mind/Spirit/Health/Focus/Chi labels and stat readouts, style headers, and model border; one CGuiListBox m_lbDesc at +0x23b4 (0x54c); four more CGuiLabel controls (+0x2900..+0x2ed0) for type/title/starting style/progress background; three 0x22c-byte CGuiProgressBar controls at +0x30c0, +0x32ec, and +0x3518 (flag word at +0x1dc); three CGuiButton controls at +0x3744 (m_btnAccept), +0x3a08 (m_btnBack), and +0x3ccc (0x2c4 each); three trailing CGuiLabels (+0x3f90..+0x4370); and four state integers at +0x4560..+0x456c.
 * 
 * Algorithm and side effects:
 * 1. Constructs base CGuiPanelBase and all 32 embedded controls, sets state fields (+0x4560 and +0x4564 to -1; +0x4568 and +0x456c to 0), and loads layout ResRef "lti_char_sum".
 * 2. Binds 27 controls by layout name (title, name, Body/Mind/Spirit/Health/Focus/Chi labels and stat labels, LabelModelBorder, lStartStyle, LabelProgBack, ProgBarBody/Mind/Spirit, ButtonAccept, ButtonBack, lStyleHeader1/2, LBDesc, LabelType, LabelTypeTitle).
 * 3. Attaches event callbacks to m_btnAccept (0x5, 0x29, 0x1d) and m_btnBack (0x5, 0x29, 0x1d), focuses m_btnAccept, registers panel callbacks (0xe, 0x1a, 0x25, 0x6, 0x2e, 0x2f), calls FinalizeLayout(), and clears flag bit 5 (0x20) on all three progress bars (+0x329c, +0x34c8, +0x36f4).
 * 4. Ensures 3D character preview panel 0x5f exists on m_pParent->GetGuiManager() (creating it via CreatePanel(0x5f, 0) if absent), attaches this panel as listener (0x56e820), and sets preview mode 3 (0x56d950) when present.
 * 
 * Compiler codegen notes (MSVC 7.1 /O2 /EHsc):
 * - Scoped CResRef and all 27 implicit CExoString temporaries share stack slot [esp+0x14] (0x14-byte local frame, EH states 0..0x3b).
 * - Inline CGuiProgressBar::ClearBarFlag5 prevents MSVC from scheduling mov ecx,[esi+0x28] ahead of the third progress bar flag clear, and inline CGuiParent::GetOverlayPanel matches all 625 instructions with zero stack delta.
 */

#include <stddef.h>

typedef unsigned int uint32_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString(const char* pszSource);
    ~CExoString();
};

class CResRef {
public:
    int m_nData0;
    int m_nData1;
    int m_nData2;
    int m_nData3;

    CResRef(const char* pszSource);
};

typedef void (__cdecl *GuiCallbackFn)(void*, void*);

class CGuiControlBase {
public:
    virtual ~CGuiControlBase();

    int m_nPad04[19];

    void RegisterEventCallback(int nEvent, void* pTarget, GuiCallbackFn pFn);
};

class CGuiLabel : public CGuiControlBase {
public:
    int m_nPad50[104];

    CGuiLabel();
};

class CGuiButton : public CGuiControlBase {
public:
    int m_nPad50[157];

    CGuiButton();
    ~CGuiButton();
};

class CGuiListBox : public CGuiControlBase {
public:
    int m_nPad50[319];

    CGuiListBox();
    ~CGuiListBox();
};

class CGuiProgressBar : public CGuiControlBase {
public:
    int m_nPad50[99];
    uint32_t m_nBarFlags;
    int m_nPad1E0[19];

    CGuiProgressBar();
    ~CGuiProgressBar();

    void ClearBarFlag5() { m_nBarFlags &= ~0x20u; }
};

class CGuiOverlayPanel {
public:
    void AttachListener(void* pPanel);
    void SetModelMode(int nMode);
};

class CGuiManager {
public:
    CGuiOverlayPanel* GetPanel(int nPanelId);
    void CreatePanel(int nPanelId, int nFlag);
};

class CGuiParent {
public:
    virtual CGuiManager* GetGuiManager();

    CGuiOverlayPanel* GetOverlayPanel(int nPanelId) {
        CGuiManager* pMgr = GetGuiManager();
        return pMgr->GetPanel(nPanelId);
    }
};

class CGuiPanelBase {
public:
    int m_nPad04[9];
    CGuiParent* m_pParent;
    int m_nPad2C[42];

    CGuiPanelBase(CGuiParent* pParent);
    virtual ~CGuiPanelBase();

    void RegisterPanelCallback(int nEvent, void* pTarget, GuiCallbackFn pFn);
    void LoadLayout(const CResRef* pResRef);
    void BindControl(CGuiControlBase* pControl, const CExoString& sName, int nFlag);
    void FinalizeLayout();
    void SetFocusControl(CGuiControlBase* pControl, int nFlag);
};

extern void __cdecl OnCharSumAccept(void* pPanel, void* pData);
extern void __cdecl OnCharSumFocus(void* pPanel, void* pData);
extern void __cdecl OnCharSumBack(void* pPanel, void* pData);
extern void __cdecl OnCharSumTab(void* pPanel, void* pData);
extern void __cdecl OnCharSumScrollUp(void* pPanel, void* pData);
extern void __cdecl OnCharSumScrollDown(void* pPanel, void* pData);

class CPanelCharSummary : public CGuiPanelBase {
public:
    CGuiLabel m_lblTitle;
    CGuiLabel m_lblName;
    CGuiLabel m_lblBody;
    CGuiLabel m_lblMind;
    CGuiLabel m_lblSpirit;
    CGuiLabel m_lblBodyStat;
    CGuiLabel m_lblMindStat;
    CGuiLabel m_lblSpiritStat;
    CGuiLabel m_lblHealth;
    CGuiLabel m_lblFocus;
    CGuiLabel m_lblChi;
    CGuiLabel m_lblHealthStat;
    CGuiLabel m_lblFocusStat;
    CGuiLabel m_lblChiStat;
    CGuiLabel m_lblUnused1;
    CGuiLabel m_lblStyleHeader1;
    CGuiLabel m_lblStyleHeader2;
    CGuiLabel m_lblModelBorder;
    CGuiListBox m_lbDesc;
    CGuiLabel m_lblType;
    CGuiLabel m_lblTypeTitle;
    CGuiLabel m_lblStartStyle;
    CGuiLabel m_lblProgBack;
    CGuiProgressBar m_pbBody;
    CGuiProgressBar m_pbMind;
    CGuiProgressBar m_pbSpirit;
    CGuiButton m_btnAccept;
    CGuiButton m_btnBack;
    CGuiButton m_btnUnused;
    CGuiLabel m_lblExtra1;
    CGuiLabel m_lblExtra2;
    CGuiLabel m_lblExtra3;
    int m_nField4560;
    int m_nField4564;
    int m_nField4568;
    int m_nField456C;

    CPanelCharSummary(CGuiParent* pParent);
    virtual ~CPanelCharSummary();
};

CPanelCharSummary::CPanelCharSummary(CGuiParent* pParent)
    : CGuiPanelBase(pParent)
    , m_lblTitle()
    , m_lblName()
    , m_lblBody()
    , m_lblMind()
    , m_lblSpirit()
    , m_lblBodyStat()
    , m_lblMindStat()
    , m_lblSpiritStat()
    , m_lblHealth()
    , m_lblFocus()
    , m_lblChi()
    , m_lblHealthStat()
    , m_lblFocusStat()
    , m_lblChiStat()
    , m_lblUnused1()
    , m_lblStyleHeader1()
    , m_lblStyleHeader2()
    , m_lblModelBorder()
    , m_lbDesc()
    , m_lblType()
    , m_lblTypeTitle()
    , m_lblStartStyle()
    , m_lblProgBack()
    , m_pbBody()
    , m_pbMind()
    , m_pbSpirit()
    , m_btnAccept()
    , m_btnBack()
    , m_btnUnused()
    , m_lblExtra1()
    , m_lblExtra2()
    , m_lblExtra3()
{
    m_nField4560 = -1;
    m_nField4564 = -1;
    m_nField4568 = 0;
    m_nField456C = 0;

    {
        CResRef resLayout("lti_char_sum");
        LoadLayout(&resLayout);
    }

    BindControl(&m_lblTitle, "LabelTitle", 1);
    BindControl(&m_lblName, "LabelName", 1);
    BindControl(&m_lblBody, "LabelBody", 1);
    BindControl(&m_lblMind, "LabelMind", 1);
    BindControl(&m_lblSpirit, "LabelSpirit", 1);
    BindControl(&m_lblBodyStat, "LabelBodyStat", 1);
    BindControl(&m_lblMindStat, "LabelMindStat", 1);
    BindControl(&m_lblSpiritStat, "LabelSpiritStat", 1);
    BindControl(&m_lblHealth, "LabelHealth", 1);
    BindControl(&m_lblFocus, "LabelFocus", 1);
    BindControl(&m_lblChi, "LabelChi", 1);
    BindControl(&m_lblHealthStat, "LabelHealthStat", 1);
    BindControl(&m_lblFocusStat, "LabelFocusStat", 1);
    BindControl(&m_lblChiStat, "LabelChiStat", 1);
    BindControl(&m_lblModelBorder, "LabelModelBorder", 1);
    BindControl(&m_lblStartStyle, "lStartStyle", 1);
    BindControl(&m_lblProgBack, "LabelProgBack", 1);
    BindControl(&m_pbBody, "ProgBarBody", 1);
    BindControl(&m_pbMind, "ProgBarMind", 1);
    BindControl(&m_pbSpirit, "ProgBarSpirit", 1);
    BindControl(&m_btnAccept, "ButtonAccept", 1);
    BindControl(&m_btnBack, "ButtonBack", 1);
    BindControl(&m_lblStyleHeader1, "lStyleHeader1", 1);
    BindControl(&m_lblStyleHeader2, "lStyleHeader2", 1);
    BindControl(&m_lbDesc, "LBDesc", 1);
    BindControl(&m_lblType, "LabelType", 1);
    BindControl(&m_lblTypeTitle, "LabelTypeTitle", 1);

    m_btnAccept.RegisterEventCallback(0x5, this, OnCharSumAccept);
    m_btnAccept.RegisterEventCallback(0x29, this, OnCharSumAccept);
    m_btnAccept.RegisterEventCallback(0x1d, this, OnCharSumFocus);

    m_btnBack.RegisterEventCallback(0x5, this, OnCharSumBack);
    m_btnBack.RegisterEventCallback(0x29, this, OnCharSumBack);
    m_btnBack.RegisterEventCallback(0x1d, this, OnCharSumFocus);

    SetFocusControl(&m_btnAccept, 0);

    RegisterPanelCallback(0xe, this, OnCharSumTab);
    RegisterPanelCallback(0x1a, this, OnCharSumTab);
    RegisterPanelCallback(0x25, this, OnCharSumBack);
    RegisterPanelCallback(0x6, this, OnCharSumBack);
    RegisterPanelCallback(0x2e, this, OnCharSumScrollUp);
    RegisterPanelCallback(0x2f, this, OnCharSumScrollDown);

    FinalizeLayout();

    m_pbBody.ClearBarFlag5();
    m_pbMind.ClearBarFlag5();
    m_pbSpirit.ClearBarFlag5();

    CGuiOverlayPanel* pModelPanel = m_pParent->GetOverlayPanel(0x5f);
    if (pModelPanel == 0) {
        m_pParent->GetGuiManager()->CreatePanel(0x5f, 0);
        pModelPanel = m_pParent->GetOverlayPanel(0x5f);
    }
    pModelPanel->AttachListener(this);

    if (m_pParent->GetOverlayPanel(0x5f) != 0) {
        m_pParent->GetOverlayPanel(0x5f)->SetModelMode(3);
    }
}
