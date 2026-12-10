// Function: je_crt_00574bf0
// Address:  0x00574bf0 (2322 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:12:51.936Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00574bf0
/*
 * Notes:
 * CPanelOptionsDifficulty::CPanelOptionsDifficulty(CGuiParent* pParent) constructs the Difficulty Options GUI panel ("lti_opt_diff") in Jade Empire's Aurora UI subsystem.
 * 
 * Object layout and embedded controls (total size >= 0x1d74):
 * - Base CGuiPanelBase (0xd4 bytes) initialized with pParent, followed by vtable installation.
 * - Embedded controls with full SEH unwind coverage (states 0..10): three CGuiButton controls at +0xd4 (m_btnAccept, 0x2c4), +0x398 (m_btnCancel), and +0x65c (m_btnDefault); left/right arrow CGuiLabels at +0x920 and +0xb10 (0x1f0 each); title label at +0xd00; two CGuiListBox controls at +0xef0 (m_lbLabels, 0x54c) and +0x143c (m_lbDiff); description and legend labels at +0x1988 and +0x1b78; a 4-byte CGuiOptionObserver at +0x1d68; and two state flags at +0x1d6c and +0x1d70.
 * 
 * Algorithm and side effects:
 * 1. Notifies g_pApp->m_pObjectMgr (+0xa0) that options opened, initializes local CGuiRect bounds and two temporary CAuroraArray<CGuiLabel*> lists, and registers panel-level cancel/default callbacks (events 0x6, 0x7, 0xb, 0x25).
 * 2. Loads layout ResRef "lti_opt_diff", binds Accept/Cancel/Default buttons and ArrowLeft/ArrowRight labels, hooks button click/focus/unfocus callbacks, configures arrow flag bits (+0x38: clear bit 2, set bit 3, clear bit 1), registers navigation callbacks (0x19, 0xd, 0x12, 0x16, 0x22), and fades overlay panel 0x6a from alpha 0.0 to 1.0 (step 0.05, duration 0.5).
 * 3. Binds TitleLabel, ListBoxLabels, ListBoxDiff, LabelDesc, and LabelLegend, clears bit 17 (0x20000) in both listboxes' flags (+0x514), and dims Accept/Default buttons to alpha 0.3 if the Jade Master lock condition triggers (m_nField1D6C != 0 or (g_pApp->m_bJadeMasterUnlocked != 0 && m_nField1D70 == 0)).
 * 4. Calls FinalizeLayout(), snapshots each listbox's item rect (+0x4e0) and font (+0x524), sizes both arrays to 2, and populates two rows (combat difficulty StrRef 0x9b and mini-game difficulty StrRef 0xa4; switch also supports 0x9c). For each entry, allocates a CGuiHighlightLabel (0x2b4, inlined ctor chaining CGuiLabel and 0xc4-byte CGuiBorder) and CGuiLabel (0x1f0), clamps non-combat entries above 2, dims Jade Master (3) mismatches to alpha 0.3 on the combat row, binds localized value/label StrRefs from static tables, sets item height to 25 and vertical alignment flag 0x10 while preserving low 3 horizontal bits, assigns into bounds-checked arrays (exobase.h line 0x72b), commits items to both listboxes, focuses m_lbLabels, and selects index 0.
 * 
 * Compiler codegen notes (MSVC 7.1 /O2 /EHsc):
 * - Scoped CResRef and implicit CExoString temporaries share stack slot [esp+0x38], keeping exact 0x58-byte local frame and EH states 0..0x1a.
 * - Inline flag setter methods on CGuiControlBase and CGuiListBox trigger callee-saved hoisting of m_lblArrowLeft/m_lblArrowRight and m_lbLabels/m_lbDiff into edi/ebp, while keeping the button addresses unhoisted so ebx remains the zero register.
 * - Accessing the static label StrRef array directly in switch and subsequent if prevents MSVC jump-threading across the switch, and splitting the value label alignment computation into a local aligns the final scratch register phase cleanly.
 */

#include <stddef.h>

typedef unsigned int uint32_t;
typedef int int32_t;

class CExoDebug {
public:
    void Assert(int nLine, const char* pszFile, const char* pszMessage);
};

class CExoBase {
public:
    int m_nPad00;
    int m_nPad04;
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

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

template <typename T>
class CAuroraArray {
public:
    int m_nCount;
    int m_nCapacity;
    T* m_pElements;

    CAuroraArray() {
        m_nCount = 0;
        m_nCapacity = 0;
        m_pElements = 0;
    }

    ~CAuroraArray() {
        if (m_pElements != 0) {
            operator delete(m_pElements);
        }
    }

    void SetSize(int nSize);

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;

    CGuiRect() {
        m_nHeight = 0;
        m_nWidth = 0;
        m_nTop = 0;
        m_nLeft = 0;
    }
};

class CGuiFadeAnim {
public:
    void StartFade(float fStart, float fEnd, float fStep, float fDuration, int nDelay, int nMode);
};

class CGuiText {
public:
    int m_nPad00[11];
    float m_fAlpha;
    uint32_t m_nAlignment;

    void SetStrRef(int nStrRef);
    void SetAlignment(uint32_t nAlignment);
};

typedef void (__cdecl *GuiCallbackFn)(void*, void*);

class CGuiControlBase {
public:
    virtual ~CGuiControlBase();
    virtual void SetRect(const CGuiRect* pRect);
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
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void InitLabel(const CGuiRect* pRect, int nFont);
    virtual void VFunc70();
    virtual void InitHighlightLabel(const CGuiRect* pRect, int nFont);

    int m_nPad04[13];
    union {
        uint32_t m_nFlags;
        struct {
            uint32_t m_bFlag0 : 1;
            uint32_t m_bFlag1 : 1;
            uint32_t m_bFlag2 : 1;
            uint32_t m_bFlag3 : 1;
            uint32_t m_bFlag4 : 1;
            uint32_t m_bFlag5 : 1;
            uint32_t m_nFlagsRest : 26;
        };
    };
    int m_nPad3C[4];
    int m_nUserData;

    void RegisterEventCallback(int nEvent, void* pTarget, GuiCallbackFn pFn);
    void SetFlagBit1(int bVal) { m_bFlag1 = bVal; }
    void SetFlagBit2(int bVal) { m_bFlag2 = bVal; }
    void SetFlagBit3(int bVal) { m_bFlag3 = bVal; }
    void SetFlagBit4(int bVal) { m_bFlag4 = bVal; }
    void SetFlagBit5(int bVal) { m_bFlag5 = bVal; }
    void SetArrowFlags() { m_nFlags = (m_nFlags & ~4u) | 8u; }
};

class CGuiLabel : public CGuiControlBase {
public:
    int m_nPad50[90];
    CGuiText m_text;
    int m_nPad1EC;

    CGuiLabel();
};

class CGuiBorder {
public:
    int m_nPad00[49];

    CGuiBorder();
    ~CGuiBorder();
};

class CGuiHighlightLabel : public CGuiLabel {
public:
    CGuiBorder m_border;

    CGuiHighlightLabel() : CGuiLabel(), m_border() {}
    virtual ~CGuiHighlightLabel();
};

class CGuiButton : public CGuiControlBase {
public:
    int m_nPad50[125];
    CGuiFadeAnim m_fadeAnim;
    int m_nPad248[31];

    CGuiButton();
    ~CGuiButton();
};

class CGuiListBox : public CGuiControlBase {
public:
    int m_nPad50[292];
    CGuiRect m_itemRect;
    int m_nPad4F0[9];
    uint32_t m_nListFlags;
    int m_nPad518[3];
    int m_nItemFont;
    int m_nPad528[9];

    CGuiListBox();
    ~CGuiListBox();

    void SetItems(CAuroraArray<CGuiLabel*>* pItems, int nArg1, int nArg2, int nArg3, int nArg4);
    void SetSelectedIndex(int nIndex, int nNotify);
    void SetListFlag17(int bVal) { if (bVal) m_nListFlags |= 0x20000u; else m_nListFlags &= ~0x20000u; }
};

class CGuiOptionObserver {
public:
    CGuiOptionObserver();
    virtual ~CGuiOptionObserver();
};

class CGuiOverlayPanel {
public:
    int m_nPad00[32];
    CGuiFadeAnim m_fadeAnim;
};

class CGuiManager {
public:
    CGuiOverlayPanel* GetPanel(int nPanelId);
};

class CGuiParent {
public:
    virtual CGuiManager* GetGuiManager();
};

class CGuiPanelBase {
public:
    int m_nPad04[52];

    CGuiPanelBase(CGuiParent* pParent);
    virtual ~CGuiPanelBase();

    void RegisterPanelCallback(int nEvent, void* pTarget, GuiCallbackFn pFn);
    void LoadLayout(const CResRef* pResRef);
    void BindControl(CGuiControlBase* pControl, const CExoString& sName, int nFlag);
    void FinalizeLayout();
    void SetFocusControl(CGuiControlBase* pControl, int nFlag);
};

class CObjectManager {
public:
    void NotifyOptionsOpened();
};

class CGameSettings {
public:
    int m_nPad00[44];
    int m_nCombatDifficulty;
    int m_nSecondaryDifficulty;
    int m_nMiniGameDifficulty;
};

class CAppGlobal {
public:
    int m_nPad00[40];
    CObjectManager* m_pObjectMgr;
    int m_nPadA4[5];
    CGameSettings* m_pSettings;
    int m_nPadBC[15141];
    int m_bJadeMasterUnlocked;
};

extern CAppGlobal* g_pApp;
extern int g_aDifficultyValueStrRefs[];
extern int g_aDifficultyLabelStrRefs[];

extern void __cdecl OnDifficultyCancel(void* pPanel, void* pData);
extern void __cdecl OnDifficultyDefault(void* pPanel, void* pData);
extern void __cdecl OnDifficultyAccept(void* pPanel, void* pData);
extern void __cdecl OnDifficultyFocus(void* pPanel, void* pData);
extern void __cdecl OnDifficultyUnfocus(void* pPanel, void* pData);
extern void __cdecl OnDifficultyLeft(void* pPanel, void* pData);
extern void __cdecl OnDifficultyRight(void* pPanel, void* pData);
extern void __cdecl OnDifficultyEvent19(void* pPanel, void* pData);
extern void __cdecl OnDifficultyEvent0D(void* pPanel, void* pData);
extern void __cdecl OnDifficultyEvent22(void* pPanel, void* pData);

class CPanelOptionsDifficulty : public CGuiPanelBase {
public:
    CGuiButton m_btnAccept;
    CGuiButton m_btnCancel;
    CGuiButton m_btnDefault;
    CGuiLabel m_lblArrowLeft;
    CGuiLabel m_lblArrowRight;
    CGuiLabel m_lblTitle;
    CGuiListBox m_lbLabels;
    CGuiListBox m_lbDiff;
    CGuiLabel m_lblDesc;
    CGuiLabel m_lblLegend;
    CGuiOptionObserver m_observer;
    int m_nField1D6C;
    int m_nField1D70;

    CPanelOptionsDifficulty(CGuiParent* pParent);
    virtual ~CPanelOptionsDifficulty();
};

CPanelOptionsDifficulty::CPanelOptionsDifficulty(CGuiParent* pParent)
    : CGuiPanelBase(pParent)
    , m_btnAccept()
    , m_btnCancel()
    , m_btnDefault()
    , m_lblArrowLeft()
    , m_lblArrowRight()
    , m_lblTitle()
    , m_lbLabels()
    , m_lbDiff()
    , m_lblDesc()
    , m_lblLegend()
    , m_observer()
{
    CGuiRect rectLabels;
    CGuiRect rectDiff;

    g_pApp->m_pObjectMgr->NotifyOptionsOpened();

    m_nField1D6C = 0;

    CAuroraArray<CGuiLabel*> arrLabels;
    CAuroraArray<CGuiLabel*> arrDiff;

    RegisterPanelCallback(0x6, this, OnDifficultyCancel);
    RegisterPanelCallback(0x7, this, OnDifficultyCancel);
    RegisterPanelCallback(0xb, this, OnDifficultyDefault);
    RegisterPanelCallback(0x25, this, OnDifficultyCancel);

    m_nField1D70 = 0;

    {
        CResRef resLayout("lti_opt_diff");
        LoadLayout(&resLayout);
    }

    BindControl(&m_btnAccept, "ButtonAccept", 1);
    BindControl(&m_btnCancel, "ButtonCancel", 1);
    BindControl(&m_btnDefault, "ButtonDefault", 1);
    BindControl(&m_lblArrowLeft, "ArrowLeft", 1);
    BindControl(&m_lblArrowRight, "ArrowRight", 1);

    m_btnAccept.RegisterEventCallback(0x5, this, OnDifficultyAccept);
    m_btnAccept.RegisterEventCallback(0x29, this, OnDifficultyAccept);
    m_btnAccept.RegisterEventCallback(0x1d, this, OnDifficultyFocus);
    m_btnAccept.RegisterEventCallback(0x1e, this, OnDifficultyUnfocus);

    m_btnCancel.RegisterEventCallback(0x5, this, OnDifficultyCancel);
    m_btnCancel.RegisterEventCallback(0x29, this, OnDifficultyCancel);
    m_btnCancel.RegisterEventCallback(0x1d, this, OnDifficultyFocus);
    m_btnCancel.RegisterEventCallback(0x1e, this, OnDifficultyUnfocus);

    m_btnDefault.RegisterEventCallback(0x5, this, OnDifficultyDefault);
    m_btnDefault.RegisterEventCallback(0x29, this, OnDifficultyDefault);
    m_btnDefault.RegisterEventCallback(0x1d, this, OnDifficultyFocus);
    m_btnDefault.RegisterEventCallback(0x1e, this, OnDifficultyUnfocus);

    m_lblArrowLeft.SetArrowFlags();
    m_lblArrowLeft.RegisterEventCallback(0x29, this, OnDifficultyLeft);
    m_lblArrowLeft.SetFlagBit1(0);

    m_lblArrowRight.SetArrowFlags();
    m_lblArrowRight.RegisterEventCallback(0x29, this, OnDifficultyRight);
    m_lblArrowRight.SetFlagBit1(0);

    RegisterPanelCallback(0x19, this, OnDifficultyEvent19);
    RegisterPanelCallback(0xd, this, OnDifficultyEvent0D);
    RegisterPanelCallback(0x12, this, OnDifficultyLeft);
    RegisterPanelCallback(0x16, this, OnDifficultyRight);
    RegisterPanelCallback(0x22, this, OnDifficultyEvent22);

    CGuiManager* pMgr = pParent->GetGuiManager();
    CGuiOverlayPanel* pOverlay = pMgr->GetPanel(0x6a);
    pOverlay->m_fadeAnim.StartFade(0.0f, 1.0f, 0.05f, 0.5f, 0, 1);

    BindControl(&m_lblTitle, "TitleLabel", 1);
    BindControl(&m_lbLabels, "ListBoxLabels", 1);
    BindControl(&m_lbDiff, "ListBoxDiff", 1);
    BindControl(&m_lblDesc, "LabelDesc", 1);
    BindControl(&m_lblLegend, "LabelLegend", 1);

    m_lbLabels.SetListFlag17(0);
    m_lbDiff.SetListFlag17(0);

    if (m_nField1D6C != 0 || (g_pApp->m_bJadeMasterUnlocked != 0 && m_nField1D70 == 0)) {
        m_btnAccept.m_fadeAnim.StartFade(1.0f, 0.3f, 0.05f, 0.5f, 0, 1);
        m_btnDefault.m_fadeAnim.StartFade(1.0f, 0.3f, 0.05f, 0.5f, 0, 1);
    }

    FinalizeLayout();

    rectLabels = m_lbLabels.m_itemRect;
    int nFontLabels = m_lbLabels.m_nItemFont;
    int nFontDiff = m_lbDiff.m_nItemFont;
    rectDiff = m_lbDiff.m_itemRect;

    arrLabels.SetSize(2);
    arrDiff.SetSize(2);

    for (unsigned int i = 0; i < 2; ++i) {
        CGuiHighlightLabel* pNameLabel = new CGuiHighlightLabel();
        CGuiLabel* pValueLabel = new CGuiLabel();

        pNameLabel->InitHighlightLabel(&rectLabels, nFontLabels);
        pValueLabel->InitLabel(&rectDiff, nFontDiff);

        pValueLabel->SetFlagBit2(0);
        pValueLabel->SetFlagBit4(1);
        pValueLabel->SetFlagBit5(0);
        pValueLabel->RegisterEventCallback(0x1d, this, OnDifficultyFocus);

        int nDifficulty = 0;
        switch (g_aDifficultyLabelStrRefs[i]) {
        case 0x9b:
            nDifficulty = g_pApp->m_pSettings->m_nCombatDifficulty;
            break;
        case 0x9c:
            nDifficulty = g_pApp->m_pSettings->m_nSecondaryDifficulty;
            break;
        case 0xa4:
            nDifficulty = g_pApp->m_pSettings->m_nMiniGameDifficulty;
            if (nDifficulty > 2) {
                nDifficulty = 2;
            }
            break;
        }

        if (g_aDifficultyLabelStrRefs[i] == 0x9b) {
            if (m_nField1D70 == 0) {
                if ((nDifficulty == 3 && g_pApp->m_bJadeMasterUnlocked == 0) ||
                    (nDifficulty != 3 && g_pApp->m_bJadeMasterUnlocked != 0)) {
                    pValueLabel->m_text.m_fAlpha = 0.3f;
                }
            }
        } else {
            if (nDifficulty == 3) {
                nDifficulty = 2;
            }
        }

        pValueLabel->m_text.SetStrRef(g_aDifficultyValueStrRefs[nDifficulty]);
        pValueLabel->m_nUserData = nDifficulty;
        pNameLabel->m_text.SetStrRef(g_aDifficultyLabelStrRefs[i]);

        rectLabels.m_nHeight = 25;
        rectDiff.m_nHeight = 25;

        pNameLabel->SetRect(&rectLabels);
        pValueLabel->SetRect(&rectDiff);

        pNameLabel->RegisterEventCallback(0x1d, this, OnDifficultyFocus);

        pNameLabel->m_text.SetAlignment((pNameLabel->m_text.m_nAlignment & 7u) | 0x10u);
        uint32_t nAlign = (pValueLabel->m_text.m_nAlignment & 7u) | 0x10u;
        pValueLabel->m_text.SetAlignment(nAlign);

        arrLabels[i] = pNameLabel;
        arrDiff[i] = pValueLabel;
    }

    m_lbLabels.SetItems(&arrLabels, 1, 0, 0, 1);
    m_lbDiff.SetItems(&arrDiff, 1, 0, 0, 1);

    SetFocusControl(&m_lbLabels, 0);
    m_lbLabels.SetSelectedIndex(0, 0);
}
