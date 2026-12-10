// Function: je_crt_0056e330
// Address:  0x0056e330 (876 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:09:39.128Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056e330
/*
 * Notes:
 * CGuiModelViewPanel::CGuiModelViewPanel(CGuiPanel* pParent) constructs the character/model preview GUI panel (UI_GUI / Engine_Runtime_CRT subsystem) used to display interactive 3D character models alongside alignment and level-up indicators.
 * 
 * Parameters and Layout:
 * - Takes a parent panel pointer (CGuiPanel* pParent, +0x08 on stack, __thiscall ret 4) and initializes the 0xd4-byte CGuiPanel base class before setting the CGuiModelViewPanel vtable.
 * - Embeds eight GUI child controls: m_Label3D (CGui3DView, +0xd4, size 0x9c), m_LabelBorder (+0x170, 0x1f0), m_LabelLevelUp (+0x360, 0x1f0), m_LabelAlignment (+0x550, 0x1f0), m_SliderAlignment (CGuiSlider, +0x740, size 0x2dc), m_LabelDisable (+0xa1c, 0x1f0), m_LabelDisableText (+0xc0c, 0x1f0), and m_LabelDelayCover (+0xdfc, 0x1f0).
 * - Initializes a 4-byte reference-counted helper at +0xfec, zeroed integer state fields at +0xff0/+0xffc/+0x1000/+0x1010/+0x1014, a 12-byte CModelViewState array/list at +0x1004, a CExoString model name at +0x1018, and float rotation speed m_fRotateSpeed = 0.5f at +0x1024.
 * 
 * Algorithm and Side Effects:
 * - Allocates a 0x1c-byte CModelViewTarget structure on the heap (stored at +0xff8) with an empty CExoString at +0x08 and m_nType = 0.
 * - Loads the GUI layout resource "lti_modelview" via CResRef, then binds all eight child controls by name ("Label3D", "LabelBorder", "lLevelUp", "lAlignment", "slAlignment", "lDisable", "disabletext", "lDelayCover").
 * - Hides Label3D, lDisable, disabletext, lLevelUp, lAlignment, and slAlignment by clearing visibility bit 0x2 at control offset +0x38, configures slAlignment flags via (flags & ~0x38) | 0x4, updates panel layout, zeroes +0xff4, and registers the panel with g_pAppManager->m_pModelViewManager (+0xb4).
 * 
 * Compiler Codegen Notes:
 * - Inline CGuiControl::SetVisible and SetSliderMode setters hoist &m_Label3D, &m_SliderAlignment, and &m_LabelLevelUp into ebp/edi while keeping zero in ebx until EH state 0xb reuses bl.
 * - Non-char CResRef storage avoids triggering /GS stack cookies, while inline BindControlByName reproduces the exact shared stack slot and 21-state SEH unwind chain.
 */

#include <new>

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    CExoString(const char* pStr);
    ~CExoString();
};

class CResRef {
public:
    int m_nData[4];

    CResRef(const char* pStr);
};

class CGuiControl {
public:
    int m_nPad00[14];
    unsigned int m_nFlags; // +0x38

    void SetVisible(int bVis) {
        if (bVis) m_nFlags |= 2;
        else m_nFlags &= ~2;
    }
    void SetSliderMode() {
        m_nFlags &= ~0x38;
        m_nFlags |= 0x4;
    }
};

class CGui3DView : public CGuiControl {
public:
    int m_nPad3c[24]; // total 0x9c bytes

    CGui3DView();
    ~CGui3DView();
};

class CGuiLabel : public CGuiControl {
public:
    int m_nPad3c[109]; // total 0x1f0 bytes

    CGuiLabel();
    ~CGuiLabel();
};

class CGuiSlider : public CGuiControl {
public:
    int m_nPad3c[168]; // total 0x2dc bytes

    CGuiSlider();
    ~CGuiSlider();
};

class CGuiPanel {
public:
    int m_nPad04[52]; // +0x04..+0xd3, total 0xd4 bytes with vptr

    CGuiPanel(CGuiPanel* pParent);
    virtual ~CGuiPanel();

    void LoadPanel(const CResRef* pResRef);
    void BindControl(CGuiControl* pControl, const CExoString* pName, int bRequired);
    void UpdateLayout();

    __forceinline void BindControlByName(CGuiControl* pControl, const char* pszName, int bRequired = 1) {
        CExoString sName(pszName);
        BindControl(pControl, &sName, bRequired);
    }
};

class CModelViewRefCounter {
public:
    int m_nVtbl; // +0x00, total 4 bytes

    CModelViewRefCounter();
    ~CModelViewRefCounter();
};

struct CModelViewState {
    int m_nField00;
    int m_nField04;
    int m_nField08;

    CModelViewState() : m_nField00(0), m_nField04(0), m_nField08(0) {}
    ~CModelViewState();
};

struct CModelViewTarget {
    int m_nType;        // +0x00
    int m_nPad04;       // +0x04
    CExoString m_sName; // +0x08..+0x13
    int m_nPad14[2];    // +0x14..+0x1b, total 0x1c bytes

    CModelViewTarget() { m_nType = 0; }
};

class CModelViewManager {
public:
    void RegisterPanel();
};

class CAppManager {
public:
    int m_nPad00[45];
    CModelViewManager* m_pModelViewManager; // +0xb4
};

extern CAppManager* g_pAppManager;

class CGuiModelViewPanel : public CGuiPanel {
public:
    CGui3DView m_Label3D;             // +0xd4..+0x16f
    CGuiLabel m_LabelBorder;          // +0x170..+0x35f
    CGuiLabel m_LabelLevelUp;         // +0x360..+0x54f
    CGuiLabel m_LabelAlignment;       // +0x550..+0x73f
    CGuiSlider m_SliderAlignment;     // +0x740..+0xa1b
    CGuiLabel m_LabelDisable;         // +0xa1c..+0xc0b
    CGuiLabel m_LabelDisableText;     // +0xc0c..+0xdfb
    CGuiLabel m_LabelDelayCover;      // +0xdfc..+0xfeb
    CModelViewRefCounter m_RefCount;  // +0xfec..+0xfef
    int m_nFieldFF0;                  // +0xff0
    int m_nFieldFF4;                  // +0xff4
    CModelViewTarget* m_pTarget;      // +0xff8
    int m_nFieldFFC;                  // +0xffc
    int m_nField1000;                 // +0x1000
    CModelViewState m_ViewState;      // +0x1004..+0x100f
    int m_nField1010;                 // +0x1010
    int m_nField1014;                 // +0x1014
    CExoString m_sCurrentModel;       // +0x1018..+0x1023
    float m_fRotateSpeed;             // +0x1024

    CGuiModelViewPanel(CGuiPanel* pParent);
};

CGuiModelViewPanel::CGuiModelViewPanel(CGuiPanel* pParent)
    : CGuiPanel(pParent),
      m_nFieldFF0(0),
      m_nFieldFFC(0),
      m_nField1000(0),
      m_nField1010(0),
      m_nField1014(0)
{
    m_fRotateSpeed = 0.5f;
    m_pTarget = new CModelViewTarget();

    {
        CResRef resRef("lti_modelview");
        LoadPanel(&resRef);
    }

    BindControlByName(&m_Label3D, "Label3D");
    m_Label3D.SetVisible(0);

    BindControlByName(&m_LabelBorder, "LabelBorder");
    BindControlByName(&m_LabelLevelUp, "lLevelUp");
    BindControlByName(&m_LabelAlignment, "lAlignment");

    BindControlByName(&m_SliderAlignment, "slAlignment");
    m_SliderAlignment.SetSliderMode();

    BindControlByName(&m_LabelDisable, "lDisable");
    m_LabelDisable.SetVisible(0);

    BindControlByName(&m_LabelDisableText, "disabletext");
    m_LabelDisableText.SetVisible(0);

    BindControlByName(&m_LabelDelayCover, "lDelayCover");

    m_LabelLevelUp.SetVisible(0);
    m_LabelAlignment.SetVisible(0);
    m_SliderAlignment.SetVisible(0);

    UpdateLayout();
    m_nFieldFF4 = 0;
    g_pAppManager->m_pModelViewManager->RegisterPanel();
}
