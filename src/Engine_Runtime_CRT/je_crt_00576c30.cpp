// Function: je_crt_00576c30
// Address:  0x00576c30 (2899 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:42:16.898Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00576c30
/*
 * Notes:
 * Constructor for CGuiPanelBrightOptions (derived from CGuiPanelBase, size 0x2058 bytes), which constructs and initializes the Brightness/Gamma calibration options panel in Jade Empire.
 * 
 * Parameters and key layout:
 * - pParent (void*, forwarded to CGuiPanelBase): parent panel or GUI manager context.
 * - Member controls constructed in order (SEH states 0..12): m_lblTitle (+0x00d4, CGuiLabel), m_lbToggle (+0x02c4, CGuiListBox), m_lbLabels (+0x0810, CGuiListBox), m_sliderBright (+0x0d5c, CGuiSlider, m_nMaxValue at +0xa8/+0xe04), m_lblDesc (+0x1038, CGuiLabel), m_btnAccept (+0x1228, CGuiButton), m_btnCancel (+0x14ec, CGuiButton), m_btnDefault (+0x17b0, CGuiButton), m_lblLegend (+0x1a74, CGuiLabel), m_aScreenLabels (+0x1c64, CExoArrayList<CGuiLabel>), m_lblArrowLeft (+0x1c70, CGuiLabel), m_lblArrowRight (+0x1e60, CGuiLabel), m_PauseGuard (+0x2050, CGamePauseGuard), and m_nField2054 (+0x2054, zeroed).
 * 
 * Algorithm and side effects:
 * 1. Loads "lti_opt_bright", binds Accept/Cancel/Default buttons and registers their click/hover handlers plus panel Cancel and Left/Right navigation callbacks.
 * 2. Binds TitleLabel, ListBoxToggle, ListBoxLabels, SliderBright, LabelDesc, LabelLegend, ArrowLeft, and ArrowRight; configures arrow flag bits (clear 0x4/set 0x8, clear 0x24/set 0x10) and registers slider/list events.
 * 3. Resizes m_aScreenLabels to 3 and binds "lScreen1".."lScreen3", calls RefreshLayout(), focuses m_lbLabels, reads prototype controls and item rects from m_lbLabels/m_lbToggle, sets aLabels size to 1 and clears aToggles (size 0).
 * 4. Allocates an inline-constructed 0x2b4-byte CGuiHighlightLabel ("Brightness", StrRef 0xa6, height 25, middle-aligned), wires button navigation targets (directions 0 and 2) to it, populates aLabels[0], conditionally creates a 0x454-byte CGuiToggleButton if aToggles is non-empty, and commits both lists via SetItems.
 * 5. Scans m_lbLabels items to locate the StrRef 0xa6 label's screen rect, aligns m_sliderBright horizontally with rcToggle, sets max range 100, converts CVideoOptions::m_fGamma (+0xac) via piecewise linear mapping (0.1..1.0 -> lower half, 1.0..3.0 -> upper half, inverted against fMax), selects item 0, and calls UpdateBrightnessDisplay().
 * 
 * Compiler details: MSVC 7.1 (/O2 /EHsc) uses an 0x8c-byte stack frame with 35 SEH states, inlined CGuiHighlightLabel/CGuiLabelInline construction, checked CExoArrayList::operator[] (exobase.h line 0x72b), and inline x87 control-word truncation for (int)fPos.
 */

struct CExoString
{
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    CExoString(const char* pStr);
    CExoString(const CExoString& rhs);
    CExoString(int nValue);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
    CExoString operator+(const CExoString& rhs) const;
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

    CGuiRect()
    {
        m_nHeight = 0;
        m_nWidth = 0;
        m_nTop = 0;
        m_nLeft = 0;
    }
};

struct CExoAssert
{
    void AssertFail(int nLine, const char* pFile, int nFlag);
};

struct CExoBase
{
    int m_pad00[2];
    CExoAssert* m_pAssert; // +0x08
};

extern CExoBase* g_pExoBase;

struct CVideoOptions
{
    int m_pad00[43];
    float m_fGamma; // +0xac
};

struct CClientApp
{
    int m_pad00[46];
    CVideoOptions* m_pOptions; // +0xb8
};

extern CClientApp* g_pClientApp;

template <class T>
struct CExoArrayList
{
    int m_nNum;
    int m_nAlloc;
    T* m_pData;

    CExoArrayList() : m_nNum(0), m_nAlloc(0), m_pData(0) {}
    ~CExoArrayList()
    {
        if (m_pData != 0)
        {
            delete m_pData;
        }
    }

    void Allocate(int nSize);

    void SetSize(int nSize)
    {
        if (nSize == 0)
        {
            if (m_pData != 0)
            {
                delete m_pData;
                m_pData = 0;
                m_nAlloc = 0;
            }
            m_nNum = 0;
        }
        else
        {
            Allocate(nSize);
            m_nNum = nSize;
        }
    }

    T& operator[](int nIndex)
    {
        if (nIndex < 0 || nIndex >= m_nNum)
        {
            g_pExoBase->m_pAssert->AssertFail(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }
};

struct CGuiText
{
    int m_pad00[3];          // +0x00..+0x0c
    unsigned int m_nStrRef;  // +0x0c
    int m_pad10[8];          // +0x10..+0x30
    unsigned int m_nAlign;   // +0x30
    int m_nPad34;            // +0x34..+0x38 (0x38 bytes)

    void SetStrRef(unsigned int nStrRef);
    void SetAlign(int nAlign);
};

struct CGuiSub98
{
    int m_pad00[49]; // 0xc4 bytes

    CGuiSub98();
    ~CGuiSub98();
};

struct CGuiSub15C
{
    int m_pad00[23];    // +0x00..+0x5c
    CGuiText m_Text;    // +0x5c..+0x94 (at +0x1b8 in CGuiLabel)

    CGuiSub15C();
    ~CGuiSub15C();
};

struct CGuiLabel;

struct CGuiListItem
{
    virtual void VStub00();
    virtual void VStub04();
    virtual void VStub08();
    virtual void VStub0C();
    virtual void VStub10();
    virtual void VStub14();
    virtual void VStub18();
    virtual void VStub1C();
    virtual void VStub20();
    virtual void VStub24();
    virtual void VStub28();
    virtual void VStub2C();
    virtual void VStub30();
    virtual void VStub34();
    virtual void VStub38();
    virtual void VStub3C();
    virtual CGuiLabel* GetLabel(); // +0x40
};

struct CGuiControlBase
{
    virtual void VStub00();
    virtual void SetRect(const CGuiRect* pRect); // +0x04
    virtual void VStub08();
    virtual void VStub0C();
    virtual void VStub10();
    virtual void VStub14();
    virtual void VStub18();
    virtual void VStub1C();
    virtual void VStub20();
    virtual void VStub24();
    virtual void VStub28();
    virtual void VStub2C();
    virtual void VStub30();
    virtual void VStub34();
    virtual void VStub38();
    virtual void VStub3C();
    virtual void VStub40();
    virtual void VStub44();
    virtual void VStub48();
    virtual void VStub4C();
    virtual void VStub50();
    virtual void VStub54();
    virtual void VStub58();
    virtual void VStub5C();
    virtual void VStub60();
    virtual void VStub64();
    virtual void VStub68();
    virtual void VStub6C();
    virtual void VStub70();
    virtual void InitLabel(const CGuiRect* pRect, CGuiControlBase* pProto); // +0x74

    CGuiRect m_Rect;        // +0x04..+0x14
    int m_pad14[9];         // +0x14..+0x38
    unsigned int m_nFlags;  // +0x38
    int m_pad3c[23];        // +0x3c..+0x98 (0x98 bytes)

    CGuiControlBase();
    ~CGuiControlBase();

    void RegisterEvent(int nEvent, void* pTarget, void* pCallback);
    void SetNavTarget(int nDir, void* pTarget);
    void SetFlags(unsigned int nClear, unsigned int nSet) { m_nFlags = (m_nFlags & ~nClear) | nSet; }
};

struct CGuiLabel : public CGuiControlBase
{
    CGuiSub98 m_Sub98;    // +0x98..+0x15c
    CGuiSub15C m_Sub15C;  // +0x15c..+0x1f0 (0x1f0 bytes)

    CGuiLabel();
    ~CGuiLabel();
};

struct CGuiLabelInline : public CGuiControlBase
{
    CGuiSub98 m_Sub98;    // +0x98..+0x15c
    CGuiSub15C m_Sub15C;  // +0x15c..+0x1f0 (0x1f0 bytes)

    __forceinline CGuiLabelInline()
    {
        m_nFlags = (m_nFlags & ~0x38) | 4;
    }
};

struct CGuiHighlightLabel : public CGuiLabelInline
{
    CGuiSub98 m_Sub1F0; // +0x1f0..+0x2b4 (0x2b4 bytes)

    __forceinline CGuiHighlightLabel() {}
    virtual void VStub00();
};

struct CGuiToggleButton : public CGuiControlBase
{
    int m_pad98[125];          // +0x98..+0x28c
    CGuiText m_Text;           // +0x28c..+0x2c4
    int m_nPad2C4;             // +0x2c4
    unsigned int m_nToggleFlags; // +0x2c8
    int m_pad2cc[98];          // +0x2cc..+0x454 (0x454 bytes)

    CGuiToggleButton();
    ~CGuiToggleButton();
};

struct CGuiSlider : public CGuiControlBase
{
    int m_pad98[4];    // +0x98..+0xa8
    int m_nMaxValue;   // +0xa8
    int m_padAc[140];  // +0xac..+0x2dc (0x2dc bytes)

    CGuiSlider();
    ~CGuiSlider();

    void SetMaxValue(int nMax);
    void SetValue(int nVal);
};

struct CGuiListBox : public CGuiControlBase
{
    int m_pad98[274];            // +0x98..+0x4e0
    CGuiRect m_ItemRect;         // +0x4e0..+0x4f0
    int m_nItemCount;            // +0x4f0
    int m_pad4f4[8];             // +0x4f4..+0x514
    unsigned int m_nPad514;      // +0x514
    unsigned char m_nItemPad;    // +0x518? Wait: 0x7dc - 0x2c4 = 0x518!
    unsigned char m_nPad519[3];  // +0x519..+0x51c
    int m_pad51c[2];             // +0x51c..+0x524
    CGuiControlBase* m_pProto;   // +0x524
    int m_pad528[9];             // +0x528..+0x54c (0x54c bytes)

    CGuiListBox();
    ~CGuiListBox();

    void SetItems(CExoArrayList<CGuiControlBase*>* pList, int bFlag1, int bFlag2, int bFlag3, int bFlag4);
    void SelectItem(int nIdx, int bFlag);
    CGuiListItem* GetItem(int nIdx);
};

struct CGuiButton : public CGuiControlBase
{
    int m_pad98[139]; // +0x98..+0x2c4 (0x2c4 bytes)

    CGuiButton();
    ~CGuiButton();
};

struct CGamePauseGuard
{
    int m_nPad;

    CGamePauseGuard();
    ~CGamePauseGuard();
};

class CGuiPanelBase
{
public:
    virtual void VStub00();

    int m_pad04[52]; // +0x04..+0xd4 (0xd4 bytes)

    CGuiPanelBase(void* pParent);
    ~CGuiPanelBase();

    void LoadLayout(const CResRef& resRef);
    void BindControl(void* pControl, const CExoString& sName, int bRequired);
    void RegisterPanelEvent(int nEvent, void* pTarget, void* pCallback);
    void RefreshLayout();
    void SetFocusedControl(void* pControl, int bFlag);
};

extern void OnBrightAccept();
extern void OnBrightControlHover();
extern void OnBrightCancel();
extern void OnBrightDefault();
extern void OnBrightArrowLeft();
extern void OnBrightArrowRight();
extern void OnBrightSliderChanged();
extern void OnBrightListNav();
extern void OnBrightLabelClick();

class CGuiPanelBrightOptions : public CGuiPanelBase
{
public:
    CGuiLabel m_lblTitle;                     // +0x00d4
    CGuiListBox m_lbToggle;                   // +0x02c4
    CGuiListBox m_lbLabels;                   // +0x0810
    CGuiSlider m_sliderBright;                // +0x0d5c
    CGuiLabel m_lblDesc;                      // +0x1038
    CGuiButton m_btnAccept;                   // +0x1228
    CGuiButton m_btnCancel;                   // +0x14ec
    CGuiButton m_btnDefault;                  // +0x17b0
    CGuiLabel m_lblLegend;                    // +0x1a74
    CExoArrayList<CGuiLabel> m_aScreenLabels; // +0x1c64
    CGuiLabel m_lblArrowLeft;                 // +0x1c70
    CGuiLabel m_lblArrowRight;                // +0x1e60
    CGamePauseGuard m_PauseGuard;             // +0x2050
    int m_nField2054;                         // +0x2054

    CGuiPanelBrightOptions(void* pParent);
    void UpdateBrightnessDisplay();
};

CGuiPanelBrightOptions::CGuiPanelBrightOptions(void* pParent)
    : CGuiPanelBase(pParent)
    , m_nField2054(0)
{
    CGuiRect rcToggle;
    CGuiRect rcLabel;
    CExoArrayList<CGuiControlBase*> aToggles;
    CExoArrayList<CGuiControlBase*> aLabels;

    LoadLayout("lti_opt_bright");
    BindControl(&m_btnAccept, "ButtonAccept", 1);
    BindControl(&m_btnCancel, "ButtonCancel", 1);
    BindControl(&m_btnDefault, "ButtonDefault", 1);

    m_btnAccept.RegisterEvent(5, this, (void*)&OnBrightAccept);
    m_btnAccept.RegisterEvent(0x29, this, (void*)&OnBrightAccept);
    m_btnAccept.RegisterEvent(0x1d, this, (void*)&OnBrightControlHover);

    m_btnCancel.RegisterEvent(5, this, (void*)&OnBrightCancel);
    m_btnCancel.RegisterEvent(0x29, this, (void*)&OnBrightCancel);
    m_btnCancel.RegisterEvent(0x1d, this, (void*)&OnBrightControlHover);

    m_btnDefault.RegisterEvent(5, this, (void*)&OnBrightDefault);
    m_btnDefault.RegisterEvent(0x29, this, (void*)&OnBrightDefault);
    m_btnDefault.RegisterEvent(0x1d, this, (void*)&OnBrightControlHover);

    RegisterPanelEvent(6, this, (void*)&OnBrightCancel);
    RegisterPanelEvent(0x25, this, (void*)&OnBrightCancel);
    RegisterPanelEvent(0x12, this, (void*)&OnBrightArrowLeft);
    RegisterPanelEvent(0x16, this, (void*)&OnBrightArrowRight);

    BindControl(&m_lblTitle, "TitleLabel", 1);
    BindControl(&m_lbToggle, "ListBoxToggle", 1);
    BindControl(&m_lbLabels, "ListBoxLabels", 1);
    BindControl(&m_sliderBright, "SliderBright", 1);
    BindControl(&m_lblDesc, "LabelDesc", 1);
    BindControl(&m_lblLegend, "LabelLegend", 1);
    BindControl(&m_lblArrowLeft, "ArrowLeft", 1);
    BindControl(&m_lblArrowRight, "ArrowRight", 1);

    m_lblArrowLeft.SetFlags(4, 8);
    m_lblArrowLeft.SetFlags(0x24, 0x10);
    m_lblArrowLeft.RegisterEvent(0, this, (void*)&OnBrightArrowLeft);

    m_lblArrowRight.SetFlags(4, 8);
    m_lblArrowRight.SetFlags(0x24, 0x10);
    m_lblArrowRight.RegisterEvent(0, this, (void*)&OnBrightArrowRight);

    RegisterPanelEvent(0x2d, this, (void*)&OnBrightSliderChanged);

    m_lbLabels.RegisterEvent(0x12, this, (void*)&OnBrightArrowLeft);
    m_lbLabels.RegisterEvent(0x16, this, (void*)&OnBrightArrowRight);
    m_lbLabels.RegisterEvent(0x19, this, (void*)&OnBrightListNav);
    m_lbLabels.RegisterEvent(0x0d, this, (void*)&OnBrightListNav);

    CExoString sPrefix("lScreen");
    m_aScreenLabels.SetSize(3);
    for (int i = 0; i < 3; ++i)
    {
        CExoString sName(sPrefix);
        {
            CExoString sNum(i + 1);
            sName = sName + sNum;
        }
        BindControl(&m_aScreenLabels[i], sName, 1);
    }

    RefreshLayout();
    SetFocusedControl(&m_lbLabels, 0);

    CGuiControlBase* pLabelProto = m_lbLabels.m_pProto;
    rcLabel = m_lbLabels.m_ItemRect;
    rcToggle = m_lbToggle.m_ItemRect;
    CGuiControlBase* pToggleProto = m_lbToggle.m_pProto;
    int nTogglePad = m_lbToggle.m_nItemPad;

    aLabels.SetSize(1);
    aToggles.SetSize(0);

    CGuiHighlightLabel* pLabel = new CGuiHighlightLabel();
    pLabel->InitLabel(&rcLabel, pLabelProto);
    pLabel->m_Sub15C.m_Text.SetStrRef(0xa6);
    rcLabel.m_nHeight = 25;
    pLabel->SetRect(&rcLabel);
    pLabel->RegisterEvent(5, this, (void*)&OnBrightLabelClick);
    pLabel->RegisterEvent(9, this, (void*)&OnBrightLabelClick);
    pLabel->RegisterEvent(0x1d, this, (void*)&OnBrightControlHover);

    m_btnAccept.SetNavTarget(0, pLabel);
    m_btnAccept.SetNavTarget(2, pLabel);
    m_btnCancel.SetNavTarget(0, pLabel);
    m_btnCancel.SetNavTarget(2, pLabel);
    m_btnDefault.SetNavTarget(0, pLabel);
    m_btnDefault.SetNavTarget(2, pLabel);

    unsigned int nAlign = (pLabel->m_Sub15C.m_Text.m_nAlign & 7) | 0x10;
    pLabel->m_Sub15C.m_Text.SetAlign(nAlign);
    aLabels[0] = pLabel;

    if ((unsigned int)aToggles.m_nNum > 0)
    {
        CGuiToggleButton* pToggle = new CGuiToggleButton();
        pToggle->InitLabel(&rcToggle, pToggleProto);
        pToggle->m_nToggleFlags &= ~1;
        pToggle->m_Text.SetStrRef((pToggle->m_nToggleFlags & 1) ? 0x93 : 0x94);
        rcToggle.m_nHeight = rcLabel.m_nHeight - nTogglePad;
        pToggle->SetRect(&rcToggle);
        aToggles[0] = pToggle;
    }

    m_lbLabels.SetItems(&aLabels, 1, 0, 0, 1);
    m_lbToggle.SetItems(&aToggles, 1, 0, 0, 1);

    CGuiRect rcSlider;
    int nCount = m_lbLabels.m_nItemCount;
    for (int j = 0; j < nCount; ++j)
    {
        CGuiLabel* pItem = m_lbLabels.GetItem(j)->GetLabel();
        if (pItem != 0 && pItem->m_Sub15C.m_Text.m_nStrRef == 0xa6)
        {
            rcSlider = pItem->m_Rect;
            rcSlider.m_nTop += m_lbLabels.m_Rect.m_nTop;
        }
    }

    rcSlider.m_nLeft = rcToggle.m_nLeft;
    rcSlider.m_nWidth = rcToggle.m_nWidth;
    m_sliderBright.SetRect(&rcSlider);
    m_sliderBright.SetMaxValue(100);

    CVideoOptions* pOpt = g_pClientApp->m_pOptions;
    float fGamma = pOpt->m_fGamma;
    int nMax = m_sliderBright.m_nMaxValue;
    float fMax = (float)nMax;
    float fPos;
    if (fGamma < 1.0)
    {
        fPos = ((fGamma - 0.1f) / 0.9f) * (fMax * 0.5f);
    }
    else
    {
        float fHalf = fMax * 0.5f;
        fPos = (((fGamma - 1.0f) * 0.5f) * fHalf) + fHalf;
    }
    fPos = fMax - fPos;
    m_sliderBright.SetValue((int)fPos);

    m_lbLabels.SelectItem(0, 0);
    UpdateBrightnessDisplay();
}
