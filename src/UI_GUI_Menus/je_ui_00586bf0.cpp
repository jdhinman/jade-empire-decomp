// Function: je_ui_00586bf0
// Address:  0x00586bf0 (783 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:54:57.010Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00586bf0
/*
 * Notes:
 * CGuiStyleInfoPanel::CGuiStyleInfoPanel(int nArg) (UI_GUI_Menus / martial style information screen) constructs the martial-style detail panel, initializes all nine embedded UI sub-controls, loads the "styleinfo" GUI layout, binds each control by widget name, and registers input event handlers.
 * 
 * Parameters & Key Struct Offsets:
 * - Implicit this pointer (ECX) points to CGuiStyleInfoPanel, which inherits from CGuiPanel (size 0xd4 including vptr).
 * - Stack arg [esp+0x24] (int nArg): forwarded to CGuiPanel::CGuiPanel(int).
 * - +0x00d4: CGuiControl m_LabelStyleName1 (size 0x1f0; bound to "lStyleName").
 * - +0x02c4: CGuiListBox m_ListBoxDesc (size 0x54c; bound to "LBDesc").
 * - +0x0810: CGuiControl m_LabelStyleName2 (size 0x1f0; bound to "lStyleName").
 * - +0x0a00: CGuiControl m_LabelPower (size 0x1f0; bound to "LabelPower").
 * - +0x0bf0: CGuiControl m_LabelSpeed (size 0x1f0; bound to "LabelSpeed").
 * - +0x0de0: CGuiControl m_LabelDamage (size 0x1f0; bound to "LabelDamage").
 * - +0x0fd0: CGuiControl m_LabelMagic (size 0x1f0; bound to "LabelMagic").
 * - +0x11c0: CGuiControl m_LabelButtonB (size 0x1f0; bound to "LabelButtonB").
 * - +0x13b0: CGuiControl m_LabelButtonBText (size 0x1f0; bound to "LabelButtonBText").
 * 
 * Algorithm & Side Effects:
 * 1. Constructs base CGuiPanel(nArg), installs the CGuiStyleInfoPanel vtable, and default-constructs all nine member controls in declaration order.
 * 2. Loads the "styleinfo" GUI layout resource via StartLoadFromLayout(const CResRef&) and binds all nine controls with bRequired = 1.
 * 3. Registers panel callbacks for events 0x6 (OnStyleInfoButtonB), 0xe (OnStyleInfoClose), and 0x1a (OnStyleInfoClose), finalizes layout setup, and initially hides m_LabelButtonB via SetControlVisible(&m_LabelButtonB, 0).
 * 
 * Compiler & Codegen Notes:
 * - Straight-line constructor (0 conditional branches, 0 FP ops) compiled under MSVC 7.1 /O2 /EHsc with a 0x14-byte stack frame and 19 C++ EH unwind states (base class, 9 member controls, and 9 temporary CExoString arguments).
 * - Passing string literals directly to StartLoadFromLayout and BindControl triggers implicit CResRef/CExoString conversion, coalescing all temporary strings into the single stack slot at [esp+0x14] and emitting lea reg,[esp+0x14/0x18] argument pushes.
 */

struct CResRef {
    char m_szResRef[16];

    CResRef(const char* szName);
};

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CExoString(const char* szText);
    ~CExoString();
};

struct CGuiControl {
    unsigned char m_pad00[0x1f0];

    CGuiControl();
    ~CGuiControl();
};

struct CGuiListBox {
    unsigned char m_pad00[0x54c];

    CGuiListBox();
    ~CGuiListBox();
};

typedef void (__cdecl* PanelCallbackFn)(void*);

struct CGuiPanel {
    unsigned char m_pad00[0xd0];

    CGuiPanel(int nArg);
    virtual ~CGuiPanel();

    void StartLoadFromLayout(const CResRef& resRef);
    void BindControl(void* pControl, const CExoString& sName, int bRequired);
    void RegisterCallback(int nEventId, void* pContext, PanelCallbackFn pCallback);
    void FinalizePanel();
    void SetControlVisible(void* pControl, int bVisible);
};

extern "C" void __cdecl OnStyleInfoButtonB(void* pContext);
extern "C" void __cdecl OnStyleInfoClose(void* pContext);

struct CGuiStyleInfoPanel : public CGuiPanel {
    CGuiControl m_LabelStyleName1;      // +0x00d4
    CGuiListBox m_ListBoxDesc;          // +0x02c4
    CGuiControl m_LabelStyleName2;      // +0x0810
    CGuiControl m_LabelPower;           // +0x0a00
    CGuiControl m_LabelSpeed;           // +0x0bf0
    CGuiControl m_LabelDamage;          // +0x0de0
    CGuiControl m_LabelMagic;           // +0x0fd0
    CGuiControl m_LabelButtonB;         // +0x11c0
    CGuiControl m_LabelButtonBText;     // +0x13b0

    CGuiStyleInfoPanel(int nArg);
    virtual ~CGuiStyleInfoPanel();
};

CGuiStyleInfoPanel::CGuiStyleInfoPanel(int nArg)
    : CGuiPanel(nArg)
{
    StartLoadFromLayout("styleinfo");
    BindControl(&m_LabelStyleName1, "lStyleName", 1);
    BindControl(&m_LabelStyleName2, "lStyleName", 1);
    BindControl(&m_ListBoxDesc, "LBDesc", 1);
    BindControl(&m_LabelPower, "LabelPower", 1);
    BindControl(&m_LabelSpeed, "LabelSpeed", 1);
    BindControl(&m_LabelDamage, "LabelDamage", 1);
    BindControl(&m_LabelMagic, "LabelMagic", 1);
    BindControl(&m_LabelButtonB, "LabelButtonB", 1);
    BindControl(&m_LabelButtonBText, "LabelButtonBText", 1);

    RegisterCallback(0x6, this, OnStyleInfoButtonB);
    RegisterCallback(0xe, this, OnStyleInfoClose);
    RegisterCallback(0x1a, this, OnStyleInfoClose);
    FinalizePanel();
    SetControlVisible(&m_LabelButtonB, 0);
}
