// Function: je_crt_00554380
// Address:  0x00554380 (382 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:38:09.300Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00554380
/*
 * Notes:
 * CGuiHintPanel::CGuiHintPanel(void* pParent) constructs the HUD/UI hint overlay panel in Jade Empire's Aurora GUI subsystem (vtable at 0x006fcbd0). It invokes the CGuiPanel base constructor (0x0051d150, size 0xd4 bytes including the vtable pointer at +0x00) with pParent, installs the derived vtable, and default-constructs four embedded CGuiLabel controls (0x00513d20, 0x1f0 bytes each): m_labelBack at +0xd4, m_labelIcon at +0x2c4, m_labelHint at +0x4b4, and m_labelText at +0x6a4 (total object size 0x894 bytes).
 * 
 * It then loads the "hint" GUI layout resource via CGuiPanel::LoadLayout(const CResRef&) (0x0051b970) using an implicit CResRef temporary (0x00656c00, 16 bytes, trivial destructor). Next, it binds each member label to its named widget in the loaded layout via CGuiPanel::BindControl (0x0051d3d0) with bRequired = 1, in the order "LabelIcon", "LabelHint", "LabelText", and "LabelBack", each implicitly constructing and destroying a temporary CExoString (0x006534b0 / 0x005a1a50). Finally, it calls CGuiPanel::InitializeControls (0x0051d390) to finalize widget layout state.
 * 
 * Codegen note: MSVC 7.1 (/O2 /EHsc) tracks nine EH unwind states (base, four CGuiLabel members, and four temporary CExoString bindings), caches the first three member addresses in edi/ebp/ebx, and reuses the 16-byte stack slot at local+0x04 for both the CResRef and the subsequent CExoString temporaries. Passing raw string literals triggers implicit conversion, emitting lea+push on the stack temporary rather than forwarding the constructor return value in eax.
 */

class CResRef {
public:
    char m_resRef[16];

    CResRef(const char* pszName);
};

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    CExoString(const char* pszText);
    ~CExoString();
};

class CGuiLabel {
public:
    unsigned char m_data[0x1f0];

    CGuiLabel();
    ~CGuiLabel();
};

class CGuiPanel {
public:
    unsigned char m_panelData[0xd0];

    CGuiPanel(void* pParent);
    virtual ~CGuiPanel();

    void LoadLayout(const CResRef& resRef);
    void BindControl(CGuiLabel* pControl, const CExoString& sControlName, int bRequired);
    void InitializeControls();
};

class CGuiHintPanel : public CGuiPanel {
public:
    CGuiLabel m_labelBack;
    CGuiLabel m_labelIcon;
    CGuiLabel m_labelHint;
    CGuiLabel m_labelText;

    CGuiHintPanel(void* pParent);
    virtual ~CGuiHintPanel();
};

CGuiHintPanel::CGuiHintPanel(void* pParent)
    : CGuiPanel(pParent)
{
    LoadLayout("hint");
    BindControl(&m_labelIcon, "LabelIcon", 1);
    BindControl(&m_labelHint, "LabelHint", 1);
    BindControl(&m_labelText, "LabelText", 1);
    BindControl(&m_labelBack, "LabelBack", 1);
    InitializeControls();
}
