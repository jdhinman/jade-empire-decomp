// Function: je_crt_00532a50
// Address:  0x00532a50 (2219 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:16:28.353Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00532a50
/*
 * Notes:
 * CGuiStyleMapPanel::CGuiStyleMapPanel (VA 0x00532a50, 2,219 bytes, Engine_Runtime_CRT / Aurora GUI) constructs the martial-arts quick-slot style mapping panel ("stylemap"), initializes its 28 embedded GUI child controls and 11 style slot entries, binds them to layout widgets, registers input callbacks, and refreshes initial display state.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): CGuiStyleMapPanel* derived from CGuiPanel (size 0xd4, vtable 0x6f8e20).
 * - `pParent` ([esp+4]): parent GUI screen/owner forwarded to CGuiPanel::CGuiPanel.
 * - `+0x00d4..+0x1244`: ten CGuiLabel members (size 0x1f0 each): m_lblTitle, m_lblUp, m_lblDown, m_lblRight, m_lblLeft, m_lblNameUp, m_lblNameDown, m_lblNameRight, m_lblNameLeft, and m_lblCross (+0x1244).
 * - `+0x1434`: m_lstStyles (CGuiListBox, size 0x54c, with CGuiControl::m_nFlags at +0x38).
 * - `+0x1980..+0x3880`: seventeen additional CGuiLabel members (m_lblA through m_lblToLevel).
 * - `+0x3a70` (m_nSelectedSlot): unsigned char initialized to 0xff (no slot selected).
 * - `+0x3a74` (m_DefaultSlot) and `+0x3a98` (m_aSlots[10]): CStyleSlotEntry objects (size 0x24, constructed via __ehvec_ctor with non-trivial destructor).
 * 
 * Algorithm & Side Effects:
 * 1. Constructs base CGuiPanel and all embedded controls/slot entries with full C++ EH unwind states (0x00..0x1e).
 * 2. Calls LoadLayout("stylemap") and binds 28 named controls ("lTitle", "LabelUp".."lToLevel") via BindControl(&member, name, 1). Notably, "LabelDPad" and "LabelDPadText" bind to m_lblB (+0x1d60) and m_lblBText (+0x1f50) rather than the constructed m_lblDPad (+0x2140) and m_lblDPadText (+0x2330) controls.
 * 3. Registers 7 input event callbacks (event IDs 5, 6, 7, 13, 25, 18, 22), calls FinalizeLayout(), RefreshStyleDisplay(), and SetFocusControl(&m_lblCross, 0), sets m_nSelectedSlot = 0xff, and hides m_lstStyles via CGuiControl::Hide() (clearing bit 1 of m_nFlags).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Ob2 /EHsc) emits implicit-conversion temporaries (`lea reg, [esp+0x18]; push reg`) when string literals are passed to `const CExoString&` and `const CResRef&`, and allocates `&m_lblCross` to EBP and `&m_lstStyles` to EDI when CGuiControl::Hide() is inlined.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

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
    int m_nPad3c[3];       // base size 0x48

    void Hide() { m_nFlags &= ~2; }
};

class CGuiLabel : public CGuiControl {
public:
    int m_nLabelPad[106];  // total 0x1f0 bytes

    CGuiLabel();
    ~CGuiLabel();
};

class CGuiListBox : public CGuiControl {
public:
    int m_nListPad[321];   // total 0x54c bytes

    CGuiListBox();
    ~CGuiListBox();
};

class CStyleSlotEntry {
public:
    int m_nData[9]; // 0x24 bytes

    CStyleSlotEntry();
    ~CStyleSlotEntry();
};

class CGuiStyleMapPanel;
typedef void (__cdecl *GuiCallbackFn)(void*);

class CGuiPanel {
public:
    int m_nPanelPad[52]; // total 0xd4 bytes with vptr

    CGuiPanel(void* pParent);
    virtual ~CGuiPanel();

    void LoadLayout(const CResRef& resRef);
    void BindControl(CGuiControl* pControl, const CExoString& sName, int bRequired);
    void RegisterCallback(int nEventId, CGuiPanel* pTarget, GuiCallbackFn pFn);
    void FinalizeLayout();
    void SetFocusControl(CGuiControl* pControl, int bFlag);
};

class CGuiStyleMapPanel : public CGuiPanel {
public:
    CGuiLabel m_lblTitle;         // +0x00d4
    CGuiLabel m_lblUp;            // +0x02c4
    CGuiLabel m_lblDown;          // +0x04b4
    CGuiLabel m_lblRight;         // +0x06a4
    CGuiLabel m_lblLeft;          // +0x0894
    CGuiLabel m_lblNameUp;        // +0x0a84
    CGuiLabel m_lblNameDown;      // +0x0c74
    CGuiLabel m_lblNameRight;     // +0x0e64
    CGuiLabel m_lblNameLeft;      // +0x1054
    CGuiLabel m_lblCross;         // +0x1244
    CGuiListBox m_lstStyles;      // +0x1434
    CGuiLabel m_lblA;             // +0x1980
    CGuiLabel m_lblAText;         // +0x1b70
    CGuiLabel m_lblB;             // +0x1d60
    CGuiLabel m_lblBText;         // +0x1f50
    CGuiLabel m_lblDPad;          // +0x2140
    CGuiLabel m_lblDPadText;      // +0x2330
    CGuiLabel m_lblInstructions;  // +0x2520
    CGuiLabel m_lblStyleLvlT;     // +0x2710
    CGuiLabel m_lblStyleLvlB;     // +0x2900
    CGuiLabel m_lblStyleLvlR;     // +0x2af0
    CGuiLabel m_lblStyleLvlL;     // +0x2ce0
    CGuiLabel m_lblReplace;       // +0x2ed0
    CGuiLabel m_lblReplaceName;   // +0x30c0
    CGuiLabel m_lblReplaceLevel;  // +0x32b0
    CGuiLabel m_lblTo;            // +0x34a0
    CGuiLabel m_lblToName;        // +0x3690
    CGuiLabel m_lblToLevel;       // +0x3880
    unsigned char m_nSelectedSlot;// +0x3a70
    unsigned char m_nPad3a71[3];
    CStyleSlotEntry m_DefaultSlot;// +0x3a74
    CStyleSlotEntry m_aSlots[10]; // +0x3a98

    static void __cdecl OnConfirm(void* pPanel);
    static void __cdecl OnCancel(void* pPanel);
    static void __cdecl OnDPadUp(void* pPanel);
    static void __cdecl OnDPadDown(void* pPanel);
    static void __cdecl OnDPadLeft(void* pPanel);
    static void __cdecl OnDPadRight(void* pPanel);

    void RefreshStyleDisplay();
    CGuiStyleMapPanel(void* pParent);
    virtual ~CGuiStyleMapPanel();
};

CGuiStyleMapPanel::CGuiStyleMapPanel(void* pParent)
    : CGuiPanel(pParent)
{
    LoadLayout("stylemap");

    BindControl(&m_lblTitle, "lTitle", 1);
    BindControl(&m_lblUp, "LabelUp", 1);
    BindControl(&m_lblDown, "LabelDown", 1);
    BindControl(&m_lblLeft, "LabelLeft", 1);
    BindControl(&m_lblRight, "LabelRight", 1);
    BindControl(&m_lblNameUp, "LabelNameUp", 1);
    BindControl(&m_lblNameDown, "LabelNameDown", 1);
    BindControl(&m_lblNameRight, "LabelNameRight", 1);
    BindControl(&m_lblNameLeft, "LabelNameLeft", 1);
    BindControl(&m_lblA, "LabelA", 1);
    BindControl(&m_lblAText, "LabelAText", 1);
    BindControl(&m_lblB, "LabelB", 1);
    BindControl(&m_lblBText, "LabelBText", 1);
    BindControl(&m_lblB, "LabelDPad", 1);
    BindControl(&m_lblBText, "LabelDPadText", 1);
    BindControl(&m_lblInstructions, "lInstructions", 1);
    BindControl(&m_lblStyleLvlT, "lStyleLvlT", 1);
    BindControl(&m_lblStyleLvlB, "lStyleLvlB", 1);
    BindControl(&m_lblStyleLvlR, "lStyleLvlR", 1);
    BindControl(&m_lblStyleLvlL, "lStyleLvlL", 1);
    BindControl(&m_lblCross, "LabelCross", 1);
    BindControl(&m_lstStyles, "ListBoxStyles", 1);
    BindControl(&m_lblReplace, "lReplace", 1);
    BindControl(&m_lblReplaceName, "lReplaceName", 1);
    BindControl(&m_lblReplaceLevel, "lReplaceLevel", 1);
    BindControl(&m_lblTo, "lTo", 1);
    BindControl(&m_lblToName, "lToName", 1);
    BindControl(&m_lblToLevel, "lToLevel", 1);

    RegisterCallback(5, this, OnConfirm);
    RegisterCallback(6, this, OnCancel);
    RegisterCallback(7, this, OnCancel);
    RegisterCallback(13, this, OnDPadUp);
    RegisterCallback(25, this, OnDPadDown);
    RegisterCallback(18, this, OnDPadLeft);
    RegisterCallback(22, this, OnDPadRight);

    FinalizeLayout();
    RefreshStyleDisplay();
    SetFocusControl(&m_lblCross, 0);
    m_nSelectedSlot = 0xff;
    m_lstStyles.Hide();
}
