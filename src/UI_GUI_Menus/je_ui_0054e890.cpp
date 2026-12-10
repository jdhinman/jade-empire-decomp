// Function: je_ui_0054e890
// Address:  0x0054e890 (2760 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:26:56.816Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054e890
/*
 * Notes:
 * Constructor for the video options UI panel (`CGuiOptionsVideoPanel::CGuiOptionsVideoPanel(CGuiScreen* pScreen)`), loading `lti_opt_video`, copying current display settings, binding all panel controls, and dynamically constructing paired option/value buttons for the nine video configuration rows.
 * 
 * Class layout and key offsets:
 * - Inherits from `CGuiPanel` (`0xd4` bytes).
 * - State fields: `m_panelTag` (`+0xd4`), `m_bHasBothAspects` (`+0xd8`), `m_nOptionCount` (`+0x1d70`), and `m_settings` (`SVideoSettings`, 36 bytes at `+0x1d74..+0x1d97`: `m_nAdapter`, `m_nWidth`, `m_nHeight`, `m_nColorDepth`, `m_nRefreshRate`, `m_bVSync` at `+0x1d8b`, `m_bWidescreen` at `+0x1d8c`, `m_nAntiAliasing` at `+0x1d90`, `m_bShadows` at `+0x1d94`, `m_bSoftShadows` at `+0x1d95`, `m_bBloom` at `+0x1d96`).
 * - Controls: `m_lstOptions` (`+0xdc`, `0x54c` B), `m_lstValues` (`+0x628`, `0x54c` B), labels (`+0xb74`, `+0xd64`, `+0xf54`, `+0x1990`, `+0x1b80`), and buttons `m_btnAccept` (`+0x1144`), `m_btnDefaults` (`+0x1408`), `m_btnCancel` (`+0x16cc`).
 * 
 * Algorithm and side effects:
 * 1. Snapshots `g_currentVideoSettings` (9-dword copy) into `m_settings`, loads `lti_opt_video`, binds all 10 static controls, clears bit `2` on list flags (`+0x516`) and arrow labels (`+0x38`), extracts option/value template rects from each list box (`+0x524`), calls `UpdateLayout`, wires navigation and button callbacks, and tints screen control `0x6a`.
 * 2. Allocates temporary `aOptionButtons` and `aValueButtons` arrays (capacity 9) and loops `i = 0..8`, skipping option `4` (anti-aliasing) on ATI (`0x1002`) hardware when `g_bAtiAntiAliasingSupported` is zero.
 * 3. For each visible row, allocates and initializes paired `CGuiButton` instances, populates the value text via a 9-case jump-table switch: aspect-ratio availability scan (`fAspect <= 4.0f/3.0f + 0.001f`, dimming text to `0.5` gray if only one aspect ratio is available), `%i x %i` resolution string, refresh rate, VSync, anti-aliasing, shadows, soft shadows, bloom, and Advanced Settings (`case 8`).
 * 4. Submits both button lists to `m_lstOptions`/`m_lstValues` via `SetItems` and focuses `m_lstOptions`.
 * 
 * Compiler details:
 * - MSVC 7.1 `/O2 /GS /EHsc` (`sub esp, 0x98`, 29 EH unwind states, `/GS` cookie from `char szBuf[24]` and `CResRef`). Same-TU `static __declspec(noinline)` helpers `SetRefreshRateText` and `SetAntiAliasingText` match the custom `esi` + stack ABI, while `static inline SetBoolStrRef` produces the shared tail-merged `neg al; sbb eax, eax; add eax, 0x94` block across cases 3, 5, 6, and 7.
 */

#include <string.h>
extern "C" int __cdecl sprintf(char* szBuf, const char* szFmt, ...);

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    unsigned long m_nAllocTag;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();
};

class CResRef {
public:
    char m_szResRef[16];

    CResRef(const char* szName);
};

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

class CTlkTable {
public:
    CExoString Fetch(unsigned long nStrRef, int bFlag1, int bFlag2);
};

class CExoBase {
public:
    int m_nPadLead[2];
    CExoDebug* m_pExoDebug;
    int m_nPadMid;
    CTlkTable* m_pTlkTable;
};

extern CExoBase* g_pExoBase;

struct SGuiRect {
    int m_nX;
    int m_nY;
    int m_nWidth;
    int m_nHeight;

    SGuiRect() { m_nHeight = 0; m_nWidth = 0; m_nY = 0; m_nX = 0; }
};

struct SColor3f {
    float m_fR;
    float m_fG;
    float m_fB;
};

template <typename T>
class CAuroraArray {
public:
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    CAuroraArray() : m_nNum(0), m_nAllocated(0), m_pElements(0) {}
    ~CAuroraArray() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    void Allocate(int nSize);

    __forceinline void Add(const T& elem) {
        if (m_nNum > m_nAllocated) {
            g_pExoBase->m_pExoDebug->Assert(0x77c, "../commoninclude\\exobase.h", 0);
        }
        if (m_nNum == m_nAllocated) {
            int nNew = m_nAllocated ? (m_nAllocated * 2) : 16;
            Allocate(nNew);
        }
        m_pElements[m_nNum] = elem;
        m_nNum++;
    }
};

class CGuiText {
public:
    int m_nData[14];

    void SetColor(float fR, float fG, float fB, float fA, int nParam1, int nParam2);
    void SetColorVec(const SColor3f& vColor);
    void SetText(const CExoString& sText);
    void SetStrRef(unsigned long nStrRef);
};

class CGuiTemplateItem {
public:
    int m_nHeader;
    SGuiRect m_rRect;
};

class CGuiLabel {
public:
    int m_nPadBeforeFlags[14];
    unsigned long m_nFlags;
    int m_nPadAfterFlags[109];

    CGuiLabel();
    ~CGuiLabel();
    void ClearFlag(unsigned long f) { m_nFlags &= ~f; }
};

class CGuiButton {
public:
    virtual void Destruct();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void InitFromTemplate(const SGuiRect& rRect, CGuiTemplateItem* pTemplate);

    int m_nPadBody[162];
    CGuiText m_text;

    CGuiButton();
    ~CGuiButton();
    void RegisterEventHandler(int nEvent, void* pTarget, void* pCallback);
};

class CGuiListBox {
public:
    int m_nPadBeforeFlags[325];
    unsigned short m_nPadAlign;
    unsigned char m_nListFlags;
    unsigned char m_nPadAlign2;
    int m_nPadBeforeTemplate[3];
    CGuiTemplateItem* m_pItemTemplate;
    int m_nPadTail[9];

    CGuiListBox();
    ~CGuiListBox();
    void SetItems(const CAuroraArray<CGuiButton*>& aItems, int bFlag1, int bFlag2, int bFlag3, int bFlag4);
};

class CVideoPanelTag {
public:
    int m_nValue;

    CVideoPanelTag();
    ~CVideoPanelTag();
};

struct SVideoSettings {
    int m_nAdapter;
    int m_nWidth;
    int m_nHeight;
    int m_nColorDepth;
    int m_nRefreshRate;
    unsigned char m_aPadBeforeVSync[3];
    unsigned char m_bVSync;
    unsigned char m_bWidescreen;
    unsigned char m_aPadBeforeAA[3];
    int m_nAntiAliasing;
    unsigned char m_bShadows;
    unsigned char m_bSoftShadows;
    unsigned char m_bBloom;
    unsigned char m_nPadTailByte;

    SVideoSettings();
    ~SVideoSettings();
};

struct SDisplayMode {
    int m_aModeLead[4];
    unsigned int m_nWidth;
    unsigned int m_nHeight;
    int m_nModePitch;
    int m_nBpp;
    int m_nModeFormat;
    int m_nRefreshRate;
    int GetBpp() const { return m_nBpp; }
    int GetRefreshRate() const { return m_nRefreshRate; }
};

class CDisplayAdapter {
public:
    int m_aAdapterLead[10];
    unsigned int m_nModeCount;
    int m_nPadTail[370];

    SDisplayMode* GetMode(unsigned int nIndex);
};

class CAntiAliasingMode {
public:
    int m_aModeLead[4];
    unsigned int m_nSamples;
};

class CGraphicsDevice {
public:
    CAntiAliasingMode* GetAntiAliasingMode(int nIndex);
};

class CGraphicsSystem {
public:
    int m_nPadBeforeVendor[278];
    int m_nVendorId;
    int m_nPadBeforeDevice[98];
    CGraphicsDevice* m_pDevice;
};

extern CGraphicsSystem* g_pGraphics;
extern CDisplayAdapter* g_pDisplayAdapters;
extern SVideoSettings g_currentVideoSettings;
extern unsigned char g_bAtiAntiAliasingSupported;
extern unsigned long g_anOptionStrRefs[9];

class CGuiScreenButton {
public:
    int m_nPadBeforeText[32];
    CGuiText m_text;
};

class CGuiScreen {
public:
    CGuiScreenButton* GetControlById(int nControlId);
};

class CGuiPanel {
public:
    int m_nPadPanel[52];

    CGuiPanel(CGuiScreen* pScreen);
    virtual ~CGuiPanel();

    void LoadLayout(const CResRef& rLayout);
    void RegisterEventHandler(int nEvent, void* pTarget, void* pCallback);
    void BindControl(void* pControl, const CExoString& sControlName, int bRequired);
    void UpdateLayout();
    void SetFocusControl(void* pControl, int bFlag);
};

static inline void SetBoolStrRef(CGuiButton* pBtn, unsigned char bVal) { pBtn->m_text.SetStrRef(bVal ? 0x93 : 0x94); }

static __declspec(noinline) void SetRefreshRateText(CGuiButton* pButton, int nRefreshRate) {
    if (!pButton || !g_pGraphics || !g_pGraphics->m_pDevice || !g_pExoBase || !g_pExoBase->m_pTlkTable) {
        return;
    }
    CExoString sHz = g_pExoBase->m_pTlkTable->Fetch(0x1fe8b, 1, 0);
    char szBuf[32];
    sprintf(szBuf, "%i %s", nRefreshRate, sHz.m_sString);
    pButton->m_text.SetText(szBuf);
}

static __declspec(noinline) void SetAntiAliasingText(CGuiButton* pButton, int nAntiAliasing) {
    if (!pButton || !g_pGraphics || !g_pGraphics->m_pDevice) {
        return;
    }
    CAntiAliasingMode* pMode = g_pGraphics->m_pDevice->GetAntiAliasingMode(nAntiAliasing);
    if (!pMode || pMode->m_nSamples == 0) {
        pButton->m_text.SetStrRef(0x94);
    } else {
        char szBuf[16];
        sprintf(szBuf, "%ux", pMode->m_nSamples);
        pButton->m_text.SetText(szBuf);
    }
}

class CGuiOptionsVideoPanel : public CGuiPanel {
public:
    CVideoPanelTag m_panelTag;
    int m_bHasBothAspects;
    CGuiListBox m_lstOptions;
    CGuiListBox m_lstValues;
    CGuiLabel m_lblTitle;
    CGuiLabel m_lblOptions;
    CGuiLabel m_lblSettings;
    CGuiButton m_btnAccept;
    CGuiButton m_btnDefaults;
    CGuiButton m_btnCancel;
    CGuiLabel m_lblArrowLeft;
    CGuiLabel m_lblArrowRight;
    int m_nOptionCount;
    SVideoSettings m_settings;

    CGuiOptionsVideoPanel(CGuiScreen* pScreen);
    virtual ~CGuiOptionsVideoPanel();

    static void OnNavRight();
    static void OnNavLeft();
    static void OnNavUp();
    static void OnNavDown();
    static void OnCancel();
    static void OnAccept();
    static void OnDefaults();
    static void OnFocusChange();
    static void OnAdvanced();
    static void OnListSelect();
    static void OnValueConfirm();
};

CGuiOptionsVideoPanel::CGuiOptionsVideoPanel(CGuiScreen* pScreen) : CGuiPanel(pScreen) {
    SGuiRect rOptionRect;
    SGuiRect rValueRect;
    CAuroraArray<CGuiButton*> aOptionButtons;
    CAuroraArray<CGuiButton*> aValueButtons;

    m_settings = g_currentVideoSettings;

    LoadLayout("lti_opt_video");

    BindControl(&m_lblTitle, "LabelTitle", 1);
    BindControl(&m_lblOptions, "LabelOptions", 1);
    BindControl(&m_lblSettings, "LabelSettings", 1);
    BindControl(&m_btnAccept, "ButtonAccept", 1);
    BindControl(&m_btnDefaults, "ButtonDefaults", 1);
    BindControl(&m_btnCancel, "ButtonCancel", 1);
    BindControl(&m_lblArrowLeft, "LabelArrowLeft", 1);
    BindControl(&m_lblArrowRight, "LabelArrowRight", 1);
    BindControl(&m_lstOptions, "ListOptions", 1);
    m_lstOptions.m_nListFlags &= ~2;
    BindControl(&m_lstValues, "ListValues", 1);
    m_lstValues.m_nListFlags &= ~2;

    m_lblArrowLeft.ClearFlag(2);
    m_lblArrowRight.ClearFlag(2);

    CGuiTemplateItem* pOptTemplate = m_lstOptions.m_pItemTemplate;
    rOptionRect = pOptTemplate->m_rRect;
    CGuiTemplateItem* pValTemplate = m_lstValues.m_pItemTemplate;
    rValueRect = pValTemplate->m_rRect;

    UpdateLayout();

    RegisterEventHandler(0x19, this, (void*)OnNavRight);
    RegisterEventHandler(0x0d, this, (void*)OnNavLeft);
    RegisterEventHandler(0x12, this, (void*)OnNavUp);
    RegisterEventHandler(0x16, this, (void*)OnNavDown);
    RegisterEventHandler(0x06, this, (void*)OnCancel);
    RegisterEventHandler(0x25, this, (void*)OnCancel);

    m_btnAccept.RegisterEventHandler(0x05, this, (void*)OnAccept);
    m_btnAccept.RegisterEventHandler(0x29, this, (void*)OnAccept);
    m_btnAccept.RegisterEventHandler(0x1d, this, (void*)OnFocusChange);

    m_btnDefaults.RegisterEventHandler(0x05, this, (void*)OnDefaults);
    m_btnDefaults.RegisterEventHandler(0x29, this, (void*)OnDefaults);
    m_btnDefaults.RegisterEventHandler(0x1d, this, (void*)OnFocusChange);

    m_btnCancel.RegisterEventHandler(0x05, this, (void*)OnCancel);
    m_btnCancel.RegisterEventHandler(0x29, this, (void*)OnCancel);
    m_btnCancel.RegisterEventHandler(0x1d, this, (void*)OnFocusChange);

    CGuiScreenButton* pCtrl = pScreen->GetControlById(0x6a);
    pCtrl->m_text.SetColor(0.0f, 1.0f, 0.05f, 0.5f, 0, 1);

    m_nOptionCount = 9;
    aOptionButtons.Allocate(9);
    aValueButtons.Allocate(m_nOptionCount);
    m_nOptionCount = 0;

    for (unsigned int i = 0; i < 9; i++) {
        if (g_pGraphics->m_nVendorId == 0x1002 && !g_bAtiAntiAliasingSupported && i == 4) {
            continue;
        }

        CGuiButton* pOptionBtn = new CGuiButton();
        pOptionBtn->InitFromTemplate(rOptionRect, pOptTemplate);
        pOptionBtn->m_text.SetStrRef(g_anOptionStrRefs[i]);
        pOptionBtn->RegisterEventHandler(0x1d, this, (void*)OnFocusChange);
        pOptionBtn->RegisterEventHandler(0x22, this, (void*)OnListSelect);
        if (i == 8) {
            pOptionBtn->RegisterEventHandler(0x05, this, (void*)OnAdvanced);
            pOptionBtn->RegisterEventHandler(0x29, this, (void*)OnAdvanced);
        }
        aOptionButtons.Add(pOptionBtn);

        CGuiButton* pValueBtn = new CGuiButton();
        pValueBtn->InitFromTemplate(rValueRect, pValTemplate);
        pValueBtn->RegisterEventHandler(0x1d, this, (void*)OnFocusChange);
        pValueBtn->RegisterEventHandler(0x22, this, (void*)OnListSelect);
        pValueBtn->RegisterEventHandler(0x29, this, (void*)OnValueConfirm);

        switch (i) {
        case 8:
            pValueBtn->m_text.SetText("");
            pValueBtn->RegisterEventHandler(0x05, this, (void*)OnAdvanced);
            pValueBtn->RegisterEventHandler(0x29, this, (void*)OnAdvanced);
            break;
        case 0: {
            CDisplayAdapter* pAdapter = &g_pDisplayAdapters[m_settings.m_nAdapter];
            int bHasWidescreen = 0;
            int bHasStandard = 0;
            for (unsigned int j = 0; j < pAdapter->m_nModeCount; j++) {
                SDisplayMode* pMode = pAdapter->GetMode(j);
                unsigned int nW = pMode->m_nWidth;
                unsigned int nH = pMode->m_nHeight;
                float fAspect = (float)nW / (float)nH;
                if (pMode->GetBpp() == ((m_settings.m_nColorDepth + 1) << 4) &&
                    pMode->GetRefreshRate() == m_settings.m_nRefreshRate) {
                    if (fAspect <= (4.0f / 3.0f + 0.001f)) {
                        bHasStandard = 1;
                    } else {
                        bHasWidescreen = 1;
                    }
                }
            }
            m_bHasBothAspects = (bHasWidescreen && bHasStandard) ? 1 : 0;
            if (!m_bHasBothAspects) {
                m_settings.m_bWidescreen = (bHasWidescreen != 0);
                SColor3f vDim;
                vDim.m_fR = 0.5f;
                vDim.m_fG = 0.5f;
                vDim.m_fB = 0.5f;
                pValueBtn->m_text.SetColorVec(vDim);
            }
            pValueBtn->m_text.SetStrRef(m_settings.m_bWidescreen ? 0x1fc9f : 0x1fc9e);
            break;
        }
        case 1: {
            char szBuf[24];
            memset(szBuf, 0, sizeof(szBuf));
            sprintf(szBuf, "%i x %i", m_settings.m_nWidth, m_settings.m_nHeight);
            pValueBtn->m_text.SetText(szBuf);
            break;
        }
        case 2:
            SetRefreshRateText(pValueBtn, m_settings.m_nRefreshRate);
            break;
        case 3:
            SetBoolStrRef(pValueBtn, m_settings.m_bVSync);
            break;
        case 4:
            SetAntiAliasingText(pValueBtn, m_settings.m_nAntiAliasing);
            break;
        case 5:
            SetBoolStrRef(pValueBtn, m_settings.m_bShadows);
            break;
        case 6:
            SetBoolStrRef(pValueBtn, m_settings.m_bSoftShadows);
            break;
        case 7:
            SetBoolStrRef(pValueBtn, m_settings.m_bBloom);
            break;
        }

        aValueButtons.Add(pValueBtn);
        rOptionRect.m_nY += rOptionRect.m_nHeight;
        rValueRect.m_nY += rValueRect.m_nHeight;
        m_nOptionCount++;
    }

    m_lstOptions.SetItems(aOptionButtons, 1, 0, 0, 1);
    m_lstValues.SetItems(aValueButtons, 1, 0, 0, 1);
    SetFocusControl(&m_lstOptions, 0);
}
