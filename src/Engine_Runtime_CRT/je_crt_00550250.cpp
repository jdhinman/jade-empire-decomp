// Function: je_crt_00550250
// Address:  0x00550250 (1360 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:07:44.547Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00550250
/*
 * Notes:
 * CGuiE3DemoStartMenu::CGuiE3DemoStartMenu (Engine_Runtime_CRT.cpp, VA 0x00550250, 1,360 bytes, __thiscall ret 4) constructs the E3 demo start-screen GUI panel.
 * 
 * Parameters & Key Layout:
 * - `this` (ECX): inherits CGuiPanel (0xD4 bytes with vtable, installed to 0x006FBE70).
 * - Three 0x2C4-byte CGuiButton members at +0xD4, +0x398, +0x65C (ButtonDemo1..3).
 * - Seven 0x1F0-byte CGuiLabel members at +0x920..+0x14C0 (including LabelLogo at +0xEF0, LabelDescription at +0x10E0, LabelHelp at +0x12D0, LabelA at +0x14C0).
 * - Three heap-allocated 0x50-byte preview helper pointers at +0x16B0..+0x16B8.
 * - Three 16-byte saved screen extent rects at +0x16BC..+0x16DC, three 0x1F0-byte screen preview CGuiLabel controls at +0x16EC..+0x1ACC (constructed via __ehvec_ctor), and three 16-byte CGuiResRef module names at +0x1CBC..+0x1CDC.
 * - `pOwner` ([esp+0x28]): forwarded to CGuiPanel base constructor.
 * 
 * Algorithm & Side Effects:
 * Constructs all sub-objects under EH unwind states 0..11, loads layout ResRef "e3demostart", binds 10 named controls with temporary CGuiString wrappers, calls FinalizeLayout, registers panel callbacks (events 6, 11, 12) and button click callbacks (event 5), allocates 3 preview helpers via operator new(0x50), assigns demo module ResRefs ("e3start", "e3Demo2", "e3Demo3"), snapshots the 3 screen label extents (+0x04), clears visibility flag bit 1 (+0x38 &= ~2) on all 3 screen labels, and focuses ButtonDemo1.
 * 
 * Compiler Codegen:
 * MSVC 7.1 /O2 /EHsc with 25 EH states (0x00..0x18). Inline CGuiLabel::GetExtent() and HideControl() helpers match the exact scratch-register round-robin allocation from L147 through L342.
 */

#include "je_common.h"

struct CGuiRect {
    int32_t m_nLeft;
    int32_t m_nTop;
    int32_t m_nRight;
    int32_t m_nBottom;
    CGuiRect() { m_nLeft = m_nTop = m_nRight = m_nBottom = 0; }
};

struct CGuiResRef {
    uint32_t m_aWords[4];
    CGuiResRef();
    CGuiResRef(const char* szResRef);
    CGuiResRef operator=(const char* szResRef);
};

struct CGuiString {
    char* m_sString;
    uint32_t m_nLength;
    uint32_t m_nCapacity;
    CGuiString(const char* szText);
    ~CGuiString();
};

struct CGuiPanel {
    uint8_t m_pad[0xd0];
    CGuiPanel(void* pOwner);
    virtual ~CGuiPanel();
    void LoadLayout(const CGuiResRef& sResRef);
    void BindControl(void* pControl, const CGuiString& sControlName, int32_t bRequired);
    void FinalizeLayout();
    void RegisterEventCallback(int32_t nEventId, void* pTarget, void (*pfnCallback)());
    void SetFocusedControl(void* pControl, int32_t bNotify);
    void LoadLayoutByName(const char* szResRef) {
        CGuiResRef sRes(szResRef);
        LoadLayout(sRes);
    }
};

struct CGuiButton {
    uint8_t m_data[0x2c4];
    CGuiButton();
    ~CGuiButton();
    void RegisterEventCallback(int32_t nEventId, void* pTarget, void (*pfnCallback)());
};

struct CGuiLabel {
    uint32_t m_pVtable;
    CGuiRect m_extent;
    uint8_t m_pad1[0x24];
    uint32_t m_nFlags;
    uint8_t m_pad2[0x1b4];
    CGuiLabel();
    ~CGuiLabel();
    const CGuiRect& GetExtent() const { return m_extent; }
    void HideControl() { m_nFlags &= ~2u; }
};

struct CDemoPreviewObject {
    uint8_t m_data[0x50];
    CDemoPreviewObject();
};

extern void OnDemoMenuEvent6();
extern void OnDemoMenuEvent11();
extern void OnDemoMenuEvent12();
extern void OnDemoButtonClick1();
extern void OnDemoButtonClick2();
extern void OnDemoButtonClick3();

struct CGuiE3DemoStartMenu : CGuiPanel {
    CGuiButton m_btnDemo1;
    CGuiButton m_btnDemo2;
    CGuiButton m_btnDemo3;
    CGuiLabel m_lblUnused0;
    CGuiLabel m_lblUnused1;
    CGuiLabel m_lblUnused2;
    CGuiLabel m_lblLogo;
    CGuiLabel m_lblDescription;
    CGuiLabel m_lblHelp;
    CGuiLabel m_lblPromptA;
    CDemoPreviewObject* m_pPreview0;
    CDemoPreviewObject* m_pPreview1;
    CDemoPreviewObject* m_pPreview2;
    CGuiRect m_aSavedScreenExtents[3];
    CGuiLabel m_aScreenLabels[3];
    CGuiResRef m_aDemoModuleResRefs[3];

    CGuiE3DemoStartMenu(void* pOwner);
    virtual ~CGuiE3DemoStartMenu();
};

CGuiE3DemoStartMenu::CGuiE3DemoStartMenu(void* pOwner)
    : CGuiPanel(pOwner)
{
    LoadLayoutByName("e3demostart");
    BindControl(&m_btnDemo1, "ButtonDemo1", 1);
    BindControl(&m_btnDemo2, "ButtonDemo2", 1);
    BindControl(&m_btnDemo3, "ButtonDemo3", 1);
    BindControl(&m_aScreenLabels[0], "LabelScreen1", 1);
    BindControl(&m_aScreenLabels[1], "LabelScreen2", 1);
    BindControl(&m_aScreenLabels[2], "LabelScreen3", 1);
    BindControl(&m_lblLogo, "LabelLogo", 1);
    BindControl(&m_lblDescription, "LabelDescription", 1);
    BindControl(&m_lblHelp, "LabelHelp", 1);
    BindControl(&m_lblPromptA, "LabelA", 1);
    FinalizeLayout();
    RegisterEventCallback(6, this, OnDemoMenuEvent6);
    RegisterEventCallback(11, this, OnDemoMenuEvent11);
    RegisterEventCallback(12, this, OnDemoMenuEvent12);
    m_btnDemo1.RegisterEventCallback(5, this, OnDemoButtonClick1);
    m_btnDemo2.RegisterEventCallback(5, this, OnDemoButtonClick2);
    m_btnDemo3.RegisterEventCallback(5, this, OnDemoButtonClick3);
    m_pPreview0 = new CDemoPreviewObject();
    m_pPreview1 = new CDemoPreviewObject();
    m_pPreview2 = new CDemoPreviewObject();
    m_aDemoModuleResRefs[0] = "e3start";
    m_aDemoModuleResRefs[1] = "e3Demo2";
    m_aDemoModuleResRefs[2] = "e3Demo3";
    m_aSavedScreenExtents[0] = m_aScreenLabels[0].GetExtent();
    m_aSavedScreenExtents[1] = m_aScreenLabels[1].GetExtent();
    m_aSavedScreenExtents[2] = m_aScreenLabels[2].GetExtent();
    m_aScreenLabels[0].HideControl();
    m_aScreenLabels[1].HideControl();
    m_aScreenLabels[2].HideControl();
    SetFocusedControl(&m_btnDemo1, 0);
}
