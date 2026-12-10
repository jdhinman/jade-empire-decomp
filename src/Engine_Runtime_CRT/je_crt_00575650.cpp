// Function: je_crt_00575650
// Address:  0x00575650 (2750 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:34:04.757Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00575650
/*
 * Notes:
 * Constructor for CGuiPanelAudioOptions (derived from CGuiPanelBase, size 0x1d6c bytes), which constructs and populates the Audio Options menu panel in Jade Empire.
 * 
 * Parameters and key layout:
 * - pParent (void*, forwarded to CGuiPanelBase): parent panel or GUI host context.
 * - Member controls initialized in order (SEH states 0..10): m_lblTitle (+0x00d4, CGuiLabel), m_lbLabels (+0x02c4, CGuiListBox), m_lbSliders (+0x0810, CGuiListBox), m_lblDesc (+0x0d5c, CGuiLabel), m_lblLegend (+0x0f4c, CGuiLabel), m_btnAccept (+0x113c, CGuiButton), m_btnCancel (+0x1400, CGuiButton), m_btnDefault (+0x16c4, CGuiButton), m_lblArrowLeft (+0x1988, CGuiLabel), m_lblArrowRight (+0x1b78, CGuiLabel), and m_PauseGuard (+0x1d68, CGamePauseGuard).
 * - Prototype fields read from list boxes: m_ItemRect (+0x4e0), m_nListFlags (+0x516), m_nItemPad (+0x518), and m_pProto (+0x524).
 * 
 * Algorithm and side effects:
 * 1. Loads layout resource "lti_opt_audio", binds buttons, arrows, and list boxes, registers click/hover/navigation callbacks on buttons, arrows, and the panel, clears list flag bit 2 on m_lbLabels, binds title/description/legend labels, calls RefreshLayout(), and focuses m_lbLabels.
 * 2. Allocates 5-entry CExoArrayList<CGuiControlBase*> arrays (aLabels and aSliders) corresponding to g_anAudioOptionStrRefs[0..4] (0x87 Master, 0x88 Music, 0x89 Voice, 0x8a SFX, 0x1fbff Subtitles).
 * 3. For each entry: allocates a 0x2b4-byte CGuiHighlightLabel and, for volume rows, a 0x2dc-byte CGuiSlider; initializes each slider with range 100, loads the current volume from g_pClientApp->GetOptions() (+0xb8, offsets +0x90..+0x9c) via a 4-case jump-table switch, and logs the scaled percentage via g_pExoBase->GetLog(). For the subtitles entry (0x1fbff), allocates a CGuiLabel initialized via virtual InitCustom with default CGuiTextDef and CGuiBorderDef, sets StrRef 0x93/0x94 from g_bSubtitlesEnabled, aligns text (0x12), and stores it in aSliders[i].
 * 4. Applies StrRef, 25px row height, hover/slider callbacks, commits both lists via SetItems, and selects row 0.
 * 
 * Compiler details: MSVC 7.1 (/O2 /EHsc) uses a 0x150-byte stack frame with 30 SEH states, inlined CGuiHighlightLabel construction, checked CExoArrayList::operator[] (exobase.h line 0x72b), and a 4-entry switch jump table.
 */

struct CExoString
{
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    CExoString(const char* pStr);
    CExoString(int nValue);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
};

struct CResRef
{
    int m_nData[4];

    CResRef();
    CResRef(const char* pStr);
};

struct CVector
{
    float m_fX;
    float m_fY;
    float m_fZ;

    CVector(float x, float y, float z) : m_fX(x), m_fY(y), m_fZ(z) {}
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

struct CExoDebugLog
{
    void LogString(int nLevel, const CExoString* pStr);
};

struct CExoBase
{
    int m_pad00[2];
    CExoAssert* m_pAssert;    // +0x08
    int m_pad0c;
    CExoDebugLog* m_pLog;     // +0x10
    CExoDebugLog* GetLog() { return m_pLog; }
};

extern CExoBase* g_pExoBase;

struct CAudioOptions
{
    int m_pad00[36];
    int m_nMasterVolume;  // +0x90
    int m_nMusicVolume;   // +0x94
    int m_nVoiceVolume;   // +0x98
    int m_nSfxVolume;     // +0x9c
};

struct CClientApp
{
    int m_pad00[46];
    CAudioOptions* m_pOptions; // +0xb8
    CAudioOptions* GetOptions() { return m_pOptions; }
};

extern CClientApp* g_pClientApp;
extern unsigned int g_anAudioOptionStrRefs[5];
extern unsigned char g_bSubtitlesEnabled;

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

    void SetSize(int nSize);

    T& operator[](int nIndex)
    {
        if (nIndex < 0 || nIndex >= m_nNum)
        {
            g_pExoBase->m_pAssert->AssertFail(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }
};

struct CGuiTextDef
{
    CExoString m_sText;  // +0x00..+0x0c
    int m_pad0c[11];     // +0x0c..+0x38 (0x38 bytes)

    CGuiTextDef();
};

struct CGuiBorderDef
{
    int m_pad00[22];     // 0x58 bytes

    CGuiBorderDef(const CResRef& r1, const CResRef& r2, const CResRef& r3, int nMode, int nFlag1, float fAlpha, const CVector& color, int nFlag2);
};

struct CGuiText
{
    int m_pad00[12];       // +0x00..+0x30
    unsigned int m_nAlign; // +0x30
    int m_nPad34;          // +0x34..+0x38 (0x38 bytes)

    void SetStrRef(unsigned int nStrRef);
    void SetAlign(int nAlign);
    void SetVerticalAlign(unsigned int nBits) { unsigned int nAlign = (m_nAlign & 7) | nBits; SetAlign(nAlign); }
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
    virtual void InitSlider(const CGuiRect* pRect, CGuiControlBase* pProto); // +0x6c
    virtual void InitCustom(const CGuiRect* pRect, const CGuiTextDef& textDef, const CGuiBorderDef& borderDef); // +0x70
    virtual void InitLabel(const CGuiRect* pRect, CGuiControlBase* pProto);  // +0x74

    CGuiRect m_Rect;        // +0x04..+0x14
    int m_pad14[9];         // +0x14..+0x38
    unsigned int m_nFlags;  // +0x38

    void RegisterEvent(int nEvent, void* pTarget, void* pCallback);
    void SetFlags(unsigned int nClear, unsigned int nSet) { m_nFlags = (m_nFlags & ~nClear) | nSet; }
    void ClearFlag2() { m_nFlags &= ~2; }
};

struct CGuiLabel : public CGuiControlBase
{
    int m_pad3c[95];       // +0x3c..+0x1b8
    CGuiText m_Text;       // +0x1b8..+0x1f0 (0x1f0 bytes)

    CGuiLabel();
    ~CGuiLabel();
};

struct CGuiSub1F0
{
    int m_pad00[49]; // 0xc4 bytes

    CGuiSub1F0();
    ~CGuiSub1F0();
};

struct CGuiHighlightLabel : public CGuiLabel
{
    CGuiSub1F0 m_Sub1F0; // +0x1f0..+0x2b4 (0x2b4 bytes)

    virtual void VStub00();
};

struct CGuiSlider : public CGuiControlBase
{
    int m_pad3c[28]; // +0x3c..+0xac
    int m_nValue;    // +0xac
    int m_padB0[139]; // +0xb0..+0x2dc (0x2dc bytes)

    CGuiSlider();
    ~CGuiSlider();

    void SetMaxValue(int nMax);
    void SetValue(int nVal);
};

struct CGuiListBox : public CGuiControlBase
{
    int m_pad3c[297];              // +0x3c..+0x4e0
    CGuiRect m_ItemRect;           // +0x4e0..+0x4f0
    int m_pad4f0[9];               // +0x4f0..+0x514
    unsigned short m_nPad514;      // +0x514
    unsigned char m_nListFlags;    // +0x516
    unsigned char m_nPad517;       // +0x517
    unsigned char m_nItemPad;      // +0x518
    unsigned char m_nPad519[3];    // +0x519..+0x51c
    int m_pad51c[2];               // +0x51c..+0x524
    CGuiControlBase* m_pProto;     // +0x524
    int m_pad528[9];               // +0x528..+0x54c (0x54c bytes)

    CGuiListBox();
    ~CGuiListBox();

    void SetItems(CExoArrayList<CGuiControlBase*>* pList, int bFlag1, int bFlag2, int bFlag3, int bFlag4);
    void SelectItem(int nIdx, int bFlag);
    void ClearListFlag2() { m_nListFlags &= ~2; }
};

struct CGuiButton : public CGuiControlBase
{
    int m_pad3c[162]; // +0x3c..+0x2c4 (0x2c4 bytes)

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

extern void OnAudioAccept();
extern void OnAudioControlHover();
extern void OnAudioCancel();
extern void OnAudioDefault();
extern void OnAudioArrowLeft();
extern void OnAudioArrowRight();
extern void OnAudioPanelUp();
extern void OnAudioPanelDown();
extern void OnAudioSliderChanged();

class CGuiPanelAudioOptions : public CGuiPanelBase
{
public:
    CGuiLabel m_lblTitle;            // +0x00d4
    CGuiListBox m_lbLabels;          // +0x02c4
    CGuiListBox m_lbSliders;         // +0x0810
    CGuiLabel m_lblDesc;             // +0x0d5c
    CGuiLabel m_lblLegend;           // +0x0f4c
    CGuiButton m_btnAccept;          // +0x113c
    CGuiButton m_btnCancel;          // +0x1400
    CGuiButton m_btnDefault;         // +0x16c4
    CGuiLabel m_lblArrowLeft;        // +0x1988
    CGuiLabel m_lblArrowRight;       // +0x1b78
    CGamePauseGuard m_PauseGuard;    // +0x1d68

    CGuiPanelAudioOptions(void* pParent);
};

CGuiPanelAudioOptions::CGuiPanelAudioOptions(void* pParent)
    : CGuiPanelBase(pParent)
{
    CExoString sValText;
    CGuiRect rcLabel;
    CGuiRect rcSlider;
    CExoArrayList<CGuiControlBase*> aLabels;
    CExoArrayList<CGuiControlBase*> aSliders;

    LoadLayout("lti_opt_audio");
    BindControl(&m_btnAccept, "ButtonAccept", 1);
    BindControl(&m_btnCancel, "ButtonCancel", 1);
    BindControl(&m_btnDefault, "ButtonDefault", 1);
    BindControl(&m_lblArrowLeft, "ArrowLeft", 1);
    BindControl(&m_lblArrowRight, "ArrowRight", 1);
    BindControl(&m_lbLabels, "ListBoxLabels", 1);
    BindControl(&m_lbSliders, "ListBoxSliders", 1);

    m_btnAccept.RegisterEvent(5, this, (void*)&OnAudioAccept);
    m_btnAccept.RegisterEvent(0x29, this, (void*)&OnAudioAccept);
    m_btnAccept.RegisterEvent(0x1d, this, (void*)&OnAudioControlHover);

    m_btnCancel.RegisterEvent(5, this, (void*)&OnAudioCancel);
    m_btnCancel.RegisterEvent(0x29, this, (void*)&OnAudioCancel);
    m_btnCancel.RegisterEvent(0x1d, this, (void*)&OnAudioControlHover);

    m_btnDefault.RegisterEvent(5, this, (void*)&OnAudioDefault);
    m_btnDefault.RegisterEvent(0x29, this, (void*)&OnAudioDefault);
    m_btnDefault.RegisterEvent(0x1d, this, (void*)&OnAudioControlHover);

    m_lblArrowLeft.SetFlags(4, 8);
    m_lblArrowLeft.ClearFlag2();
    m_lblArrowLeft.RegisterEvent(0, this, (void*)&OnAudioArrowLeft);
    m_lblArrowLeft.RegisterEvent(0x1d, this, (void*)&OnAudioControlHover);

    m_lblArrowRight.SetFlags(4, 8);
    m_lblArrowRight.ClearFlag2();
    m_lblArrowRight.RegisterEvent(0, this, (void*)&OnAudioArrowRight);
    m_lblArrowRight.RegisterEvent(0x1d, this, (void*)&OnAudioControlHover);

    m_lbLabels.ClearListFlag2();

    RegisterPanelEvent(0x19, this, (void*)&OnAudioPanelUp);
    RegisterPanelEvent(0x0d, this, (void*)&OnAudioPanelDown);
    RegisterPanelEvent(0x12, this, (void*)&OnAudioArrowLeft);
    RegisterPanelEvent(0x16, this, (void*)&OnAudioArrowRight);
    RegisterPanelEvent(6, this, (void*)&OnAudioCancel);
    RegisterPanelEvent(0x25, this, (void*)&OnAudioCancel);

    BindControl(&m_lblTitle, "TitleLabel", 1);
    BindControl(&m_lblDesc, "LabelDesc", 1);
    BindControl(&m_lblLegend, "LabelLegend", 1);

    RefreshLayout();
    SetFocusedControl(&m_lbLabels, 0);

    rcLabel = m_lbLabels.m_ItemRect;
    CGuiControlBase* pLabelProto = m_lbLabels.m_pProto;
    rcSlider = m_lbSliders.m_ItemRect;
    CGuiControlBase* pSliderProto = m_lbSliders.m_pProto;
    int nSliderPad = m_lbSliders.m_nItemPad;

    aLabels.SetSize(5);
    aSliders.SetSize(5);

    for (unsigned int i = 0; i < 5; ++i)
    {
        CGuiHighlightLabel* pLabel = new CGuiHighlightLabel();
        CGuiSlider* pSlider = (g_anAudioOptionStrRefs[i] == 0x1fbff) ? 0 : new CGuiSlider();

        pLabel->InitLabel(&rcLabel, pLabelProto);
        unsigned int nAlign = (pLabel->m_Text.m_nAlign & 7) | 0x10;
        pLabel->m_Text.SetAlign(nAlign);

        if (pSlider != 0)
        {
            pSlider->InitSlider(&rcSlider, pSliderProto);
            pSlider->SetMaxValue(100);
            int nVol;
            switch (g_anAudioOptionStrRefs[i])
            {
            case 0x87:
                nVol = g_pClientApp->GetOptions()->m_nMasterVolume;
                pSlider->SetValue(nVol);
                break;
            case 0x88:
                nVol = g_pClientApp->GetOptions()->m_nMusicVolume;
                pSlider->SetValue(nVol);
                break;
            case 0x89:
                nVol = g_pClientApp->GetOptions()->m_nVoiceVolume;
                pSlider->SetValue(nVol);
                break;
            case 0x8a:
                nVol = g_pClientApp->GetOptions()->m_nSfxVolume;
                pSlider->SetValue(nVol);
                break;
            }
            {
                CExoString sNum((pSlider->m_nValue * 100) / 100);
                sValText = sNum;
            }
            g_pExoBase->GetLog()->LogString(0, &sValText);
        }
        else if (g_anAudioOptionStrRefs[i] == 0x1fbff)
        {
            CGuiLabel* pToggle = new CGuiLabel();
            CGuiRect rcToggle = pSliderProto->m_Rect;
            rcToggle.m_nTop = rcLabel.m_nTop;
            rcToggle.m_nHeight = 25;
            pToggle->InitCustom(&rcToggle, CGuiTextDef(), CGuiBorderDef(CResRef(), CResRef(), CResRef(), 2, 0, 1.0f, CVector(1.0f, 1.0f, 1.0f), 0));
            pToggle->m_Text.SetStrRef(g_bSubtitlesEnabled ? 0x93 : 0x94);
            pToggle->m_Text.SetAlign(0x12);
            pToggle->RegisterEvent(0x1d, this, (void*)&OnAudioControlHover);
            aSliders[i] = pToggle;
        }

        pLabel->m_Text.SetStrRef(g_anAudioOptionStrRefs[i]);
        rcLabel.m_nHeight = 25;
        pLabel->SetRect(&rcLabel);
        pLabel->RegisterEvent(0x1d, this, (void*)&OnAudioControlHover);
        aLabels[i] = pLabel;

        if (pSlider != 0)
        {
            rcSlider.m_nHeight = rcLabel.m_nHeight - nSliderPad;
            pSlider->SetRect(&rcSlider);
            pSlider->RegisterEvent(0x1d, this, (void*)&OnAudioControlHover);
            pSlider->RegisterEvent(0x2d, this, (void*)&OnAudioSliderChanged);
            aSliders[i] = pSlider;
        }
    }

    m_lbLabels.SetItems(&aLabels, 1, 0, 0, 1);
    m_lbSliders.SetItems(&aSliders, 1, 0, 0, 1);
    m_lbLabels.SelectItem(0, 0);
}
