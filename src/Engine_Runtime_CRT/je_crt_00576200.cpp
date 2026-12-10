// Function: je_crt_00576200
// Address:  0x00576200 (2319 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:14:40.760Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00576200
/*
 * Notes:
 * CPanelOptionsFeedback::CPanelOptionsFeedback(CGuiParent* pParent) constructs the Feedback/Subtitles Options GUI panel ("lti_opt_feed") in Jade Empire's Aurora UI subsystem.
 * 
 * Object layout and embedded controls (total size >= 0x1f5c):
 * - Base CGuiPanelBase (0xd4 bytes) initialized with pParent, followed by vtable installation.
 * - Embedded controls with full SEH unwind coverage (states 0..11): three CGuiButton controls at +0xd4 (m_btnAccept, 0x2c4), +0x398 (m_btnCancel), and +0x65c (m_btnDefault); left/right arrow CGuiLabels at +0x920 and +0xb10 (0x1f0 each); title label at +0xd00; two CGuiListBox controls at +0xef0 (m_lbToggle, 0x54c) and +0x143c (m_lbLabels); description, legend, and subtitle labels at +0x1988, +0x1b78, and +0x1d68; and a 4-byte CGuiOptionObserver at +0x1f58.
 * 
 * Algorithm and side effects:
 * 1. Initializes two local CGuiRect bounds (rectToggle, rectLabels) and two temporary CAuroraArray<CGuiControlBase*> containers (arrToggle, arrLabels), loads layout ResRef "lti_opt_feed", binds Accept/Cancel/Default buttons and ArrowLeft/ArrowRight labels, attaches button click/focus/unfocus callbacks, configures arrow flags (+0x38: clear bit 2, set bit 3, clear bit 1), registers navigation and cancel callbacks (0x19, 0xd, 0x12, 0x16, 0x25, 0x6, 0x7), and fades overlay panel 0x6a from alpha 0.0 to 1.0 (step 0.05, duration 0.5).
 * 2. Binds TitleLabel, ListBoxToggle, ListBoxLabels, LabelDesc, LabelLegend, and LabelSubtitle, clears bit 17 (0x20000) in both listboxes' flags (+0x514), calls FinalizeLayout(), sets focus to m_lbLabels, and snapshots item rects (+0x4e0) and fonts (+0x524).
 * 3. Determines the number of feedback options to display: defaults to 3, reduced to 2 if g_pExoBase->GetTlkTable()->GetLangInfo() is null or has a non-zero language ID (+0x24, hiding the English-only third entry).
 * 4. Sizes arrLabels and arrToggle to nCount and loops i = 0..nCount-1: allocates a CGuiHighlightLabel (0x2b4, inlined ctor chaining CGuiLabel and 0xc4-byte CGuiBorder), binds label StrRef from g_aFeedbackOptionStrRefs[i], sets height 25, focus callback, and vertical alignment 0x10 (preserving low 3 horizontal bits), and stores into bounds-checked arrLabels[i] (exobase.h line 0x72b). When i <= arrToggle.m_nCount, allocates a 0x454-byte CGuiToggleControl, switches on the unsigned option StrRef (0xaa, 0xab, 0x2d2e inverted via GetGoreEnabled(), 0xa81e, 0x12342, default 0), writes the 1-bit checked bitfield at +0x2c8, sets On/Off StrRef (0x93/0x94) unless StrRef is 0xab (subtitles), configures rect/callback/alignment, and stores into arrToggle[i]; otherwise if StrRef == 0xa9 registers event 0xc on pNameLabel.
 * 5. Commits items to m_lbLabels and m_lbToggle, copies the subtitle setting into m_lblSubtitle.m_nUserData (+0x4c), aligns m_lblSubtitle vertically, calls UpdateSubtitleDisplay(0), selects index 0 in m_lbLabels, and frees both temporary arrays.
 * 
 * Compiler codegen notes (MSVC 7.1 /O2 /EHsc):
 * - Declaring g_aFeedbackOptionStrRefs as unsigned int[] produces the unsigned binary-search switch dispatch (cmp 0x2d2e; ja) and setting nVal = 0 in the default branch keeps eax free for the switch selector.
 * - Inline getters on CExoBase/CTlkTable/CAppGlobal, inline flag setters on CGuiControlBase/CGuiListBox, and explicit alignment locals reproduce all 637 instructions with zero stack delta.
 */

#include <stddef.h>

typedef unsigned int uint32_t;
typedef int int32_t;

class CExoDebug {
public:
    void Assert(int nLine, const char* pszFile, const char* pszMessage);
};

class CLanguageInfo {
public:
    int m_nPad00[9];
    int m_nLanguageId;
};

class CTlkTable {
public:
    int m_nPad00;
    CLanguageInfo* m_pLangInfo;
    CLanguageInfo* GetLangInfo() const { return m_pLangInfo; }
};

class CExoBase {
public:
    int m_nPad00;
    int m_nPad04;
    CExoDebug* m_pExoDebug;
    int m_nPad0C;
    CTlkTable* m_pTlkTable;
    CTlkTable* GetTlkTable() const { return m_pTlkTable; }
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

class CGuiToggleControl : public CGuiControlBase {
public:
    int m_nPad50[143];
    CGuiText m_text;
    int m_nPad2C0[2];
    uint32_t m_bChecked : 1;
    uint32_t m_nToggleRest : 31;
    int m_nPad2CC[98];

    CGuiToggleControl();
    virtual ~CGuiToggleControl();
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

    void SetItems(CAuroraArray<CGuiControlBase*>* pItems, int nArg1, int nArg2, int nArg3, int nArg4);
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

class CGameSettings {
public:
    int m_nPad00[48];
    int m_nOptionC0;
    int m_nSubtitleMode;
    int m_nPadC8;
    int m_nOptionCC;
    int m_nPadD0;
    int m_nOptionD4;

    int GetGoreEnabled();
};

class CAppGlobal {
public:
    int m_nPad00[46];
    CGameSettings* m_pSettings;
    CGameSettings* GetSettings() const { return m_pSettings; }
};

extern CAppGlobal* g_pApp;
extern uint32_t g_aFeedbackOptionStrRefs[];

extern void __cdecl OnFeedbackAccept(void* pPanel, void* pData);
extern void __cdecl OnFeedbackCancel(void* pPanel, void* pData);
extern void __cdecl OnFeedbackDefault(void* pPanel, void* pData);
extern void __cdecl OnFeedbackFocus(void* pPanel, void* pData);
extern void __cdecl OnFeedbackUnfocus(void* pPanel, void* pData);
extern void __cdecl OnFeedbackLeft(void* pPanel, void* pData);
extern void __cdecl OnFeedbackRight(void* pPanel, void* pData);
extern void __cdecl OnFeedbackEvent19(void* pPanel, void* pData);
extern void __cdecl OnFeedbackEvent0D(void* pPanel, void* pData);

class CPanelOptionsFeedback : public CGuiPanelBase {
public:
    CGuiButton m_btnAccept;
    CGuiButton m_btnCancel;
    CGuiButton m_btnDefault;
    CGuiLabel m_lblArrowLeft;
    CGuiLabel m_lblArrowRight;
    CGuiLabel m_lblTitle;
    CGuiListBox m_lbToggle;
    CGuiListBox m_lbLabels;
    CGuiLabel m_lblDesc;
    CGuiLabel m_lblLegend;
    CGuiLabel m_lblSubtitle;
    CGuiOptionObserver m_observer;

    CPanelOptionsFeedback(CGuiParent* pParent);
    virtual ~CPanelOptionsFeedback();

    void UpdateSubtitleDisplay(int nIndex);
};

CPanelOptionsFeedback::CPanelOptionsFeedback(CGuiParent* pParent)
    : CGuiPanelBase(pParent)
    , m_btnAccept()
    , m_btnCancel()
    , m_btnDefault()
    , m_lblArrowLeft()
    , m_lblArrowRight()
    , m_lblTitle()
    , m_lbToggle()
    , m_lbLabels()
    , m_lblDesc()
    , m_lblLegend()
    , m_lblSubtitle()
    , m_observer()
{
    CGuiRect rectToggle;
    CGuiRect rectLabels;

    CAuroraArray<CGuiControlBase*> arrToggle;
    CAuroraArray<CGuiControlBase*> arrLabels;

    {
        CResRef resLayout("lti_opt_feed");
        LoadLayout(&resLayout);
    }

    BindControl(&m_btnAccept, "ButtonAccept", 1);
    BindControl(&m_btnCancel, "ButtonCancel", 1);
    BindControl(&m_btnDefault, "ButtonDefault", 1);
    BindControl(&m_lblArrowLeft, "ArrowLeft", 1);
    BindControl(&m_lblArrowRight, "ArrowRight", 1);

    m_btnAccept.RegisterEventCallback(0x5, this, OnFeedbackAccept);
    m_btnAccept.RegisterEventCallback(0x29, this, OnFeedbackAccept);
    m_btnAccept.RegisterEventCallback(0x1d, this, OnFeedbackFocus);
    m_btnAccept.RegisterEventCallback(0x1e, this, OnFeedbackUnfocus);

    m_btnCancel.RegisterEventCallback(0x5, this, OnFeedbackCancel);
    m_btnCancel.RegisterEventCallback(0x29, this, OnFeedbackCancel);
    m_btnCancel.RegisterEventCallback(0x1d, this, OnFeedbackFocus);
    m_btnCancel.RegisterEventCallback(0x1e, this, OnFeedbackUnfocus);

    m_btnDefault.RegisterEventCallback(0x5, this, OnFeedbackDefault);
    m_btnDefault.RegisterEventCallback(0x29, this, OnFeedbackDefault);
    m_btnDefault.RegisterEventCallback(0x1d, this, OnFeedbackFocus);
    m_btnDefault.RegisterEventCallback(0x1e, this, OnFeedbackUnfocus);

    m_lblArrowLeft.SetArrowFlags();
    m_lblArrowLeft.RegisterEventCallback(0x29, this, OnFeedbackLeft);
    m_lblArrowLeft.SetFlagBit1(0);

    m_lblArrowRight.SetArrowFlags();
    m_lblArrowRight.RegisterEventCallback(0x29, this, OnFeedbackRight);
    m_lblArrowRight.SetFlagBit1(0);

    RegisterPanelCallback(0x19, this, OnFeedbackEvent19);
    RegisterPanelCallback(0xd, this, OnFeedbackEvent0D);
    RegisterPanelCallback(0x12, this, OnFeedbackLeft);
    RegisterPanelCallback(0x16, this, OnFeedbackRight);
    RegisterPanelCallback(0x25, this, OnFeedbackCancel);

    CGuiManager* pMgr = pParent->GetGuiManager();
    CGuiOverlayPanel* pOverlay = pMgr->GetPanel(0x6a);
    pOverlay->m_fadeAnim.StartFade(0.0f, 1.0f, 0.05f, 0.5f, 0, 1);

    RegisterPanelCallback(0x6, this, OnFeedbackCancel);
    RegisterPanelCallback(0x7, this, OnFeedbackCancel);

    BindControl(&m_lblTitle, "TitleLabel", 1);
    BindControl(&m_lbToggle, "ListBoxToggle", 1);
    BindControl(&m_lbLabels, "ListBoxLabels", 1);
    BindControl(&m_lblDesc, "LabelDesc", 1);
    BindControl(&m_lblLegend, "LabelLegend", 1);
    BindControl(&m_lblSubtitle, "LabelSubtitle", 1);

    m_lbLabels.SetListFlag17(0);
    m_lbToggle.SetListFlag17(0);

    FinalizeLayout();
    SetFocusControl(&m_lbLabels, 0);

    rectLabels = m_lbLabels.m_itemRect;
    int nFontLabels = m_lbLabels.m_nItemFont;
    rectToggle = m_lbToggle.m_itemRect;
    int nFontToggle = m_lbToggle.m_nItemFont;

    unsigned int nCount = 3;
    CLanguageInfo* pLang = g_pExoBase->GetTlkTable()->GetLangInfo();
    if (pLang == 0 || pLang->m_nLanguageId != 0) {
        nCount = 2;
    }

    arrLabels.SetSize(nCount);
    arrToggle.SetSize(nCount);

    for (unsigned int i = 0; i < nCount; ++i) {
        CGuiHighlightLabel* pNameLabel = new CGuiHighlightLabel();
        pNameLabel->InitHighlightLabel(&rectLabels, nFontLabels);
        pNameLabel->m_text.SetStrRef(g_aFeedbackOptionStrRefs[i]);
        rectLabels.m_nHeight = 25;
        pNameLabel->SetRect(&rectLabels);
        pNameLabel->RegisterEventCallback(0x1d, this, OnFeedbackFocus);
        uint32_t nLabelAlign = (pNameLabel->m_text.m_nAlignment & 7u) | 0x10u;
        pNameLabel->m_text.SetAlignment(nLabelAlign);
        arrLabels[i] = pNameLabel;

        if (i <= (unsigned int)arrToggle.m_nCount) {
            CGuiToggleControl* pToggle = new CGuiToggleControl();
            pToggle->InitHighlightLabel(&rectToggle, nFontToggle);

            int nVal;
            switch (g_aFeedbackOptionStrRefs[i]) {
            case 0xaa:
                nVal = g_pApp->GetSettings()->m_nOptionC0;
                break;
            case 0xab:
                nVal = g_pApp->GetSettings()->m_nSubtitleMode;
                break;
            case 0x2d2e:
                nVal = (g_pApp->GetSettings()->GetGoreEnabled() == 0);
                break;
            case 0xa81e:
                nVal = g_pApp->GetSettings()->m_nOptionCC;
                break;
            case 0x12342:
                nVal = g_pApp->GetSettings()->m_nOptionD4;
                break;
            default:
                nVal = 0;
                break;
            }

            pToggle->m_bChecked = nVal;
            if (g_aFeedbackOptionStrRefs[i] != 0xab) {
                pToggle->m_text.SetStrRef(nVal != 0 ? 0x93 : 0x94);
            }

            rectToggle.m_nHeight = 25;
            pToggle->SetRect(&rectToggle);
            pToggle->RegisterEventCallback(0x1d, this, OnFeedbackFocus);
            uint32_t nToggleAlign = (pToggle->m_text.m_nAlignment & 7u) | 0x10u;
            pToggle->m_text.SetAlignment(nToggleAlign);
            arrToggle[i] = pToggle;
        } else if (g_aFeedbackOptionStrRefs[i] == 0xa9) {
            pNameLabel->RegisterEventCallback(0xc, this, OnFeedbackUnfocus);
        }
    }

    m_lbLabels.SetItems(&arrLabels, 1, 0, 0, 1);
    m_lbToggle.SetItems(&arrToggle, 1, 0, 0, 1);

    m_lblSubtitle.m_nUserData = g_pApp->GetSettings()->m_nSubtitleMode;
    uint32_t nSubAlign = (m_lblSubtitle.m_text.m_nAlignment & 7u) | 0x10u;
    m_lblSubtitle.m_text.SetAlignment(nSubAlign);

    UpdateSubtitleDisplay(0);
    m_lbLabels.SetSelectedIndex(0, 0);
}
