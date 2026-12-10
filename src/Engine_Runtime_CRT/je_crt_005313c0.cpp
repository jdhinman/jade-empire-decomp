// Function: je_crt_005313c0
// Address:  0x005313c0 (1973 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:35:50.670Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005313c0
/*
 * Notes:
 * CGuiKeyboard::CGuiKeyboard(uint32_t nArg) (Engine_Runtime_CRT.cpp / GUI virtual keyboard panel, 1,973 B, 537 instructions) constructs and wires up the on-screen symbol/character entry keyboard panel (`lti_symbols`).
 * 
 * Parameters & Key Struct Layout:
 * - `this` (`CGuiKeyboard*`, inherits `CGuiPanel`, base size `0xd4`, `m_pStrProvider` at +0x28):
 *   - Three `CGuiLabel` controls (`sizeof = 0x1f0`): `m_lblLegend` (+0x00d4), `m_lblTitle` (+0x02c4), `m_lblText` (+0x04b4).
 *   - Template button `m_btnAlphaTmpl` (`CGuiButton`, `sizeof = 0x2c4`, `m_rect` at +0x04) at +0x06a4.
 *   - Character grid array `m_aCharButtons[72]` at +0x0968 (`72 * 0x2c4 = 0xc720` B, initialized via `__ehvec_ctor`).
 *   - Seven control `CGuiButton`s: `m_btnSpace` (+0xd088), `m_btnDone` (+0xd34c), `m_btnCancel` (+0xd610), `m_btnDefault` (+0xd8d4), `m_btnAlpha` (+0xdb98), `m_btnBackspace` (+0xde5c), `m_btnClear` (+0xe120).
 *   - Two `CExoString` members: `m_sText` (+0xe3e4) and `m_sDefaultText` (+0xe3f0).
 *   - State fields: zeroed dwords at +0xe3fc, +0xe400, +0xe408, +0xe40c, `m_nRowCount` (+0xe414), and `m_nCharCount` (+0xe418).
 * 
 * Algorithm & Side Effects:
 * 1. Constructs base `CGuiPanel(nArg)`, all 3 labels, the template button, the 72-button grid array, 7 action buttons, and 2 strings.
 * 2. Zeroes state fields and loads panel layout `lti_symbols` via `LoadLayout(const CResRef&)`.
 * 3. Registers panel-level handlers (`0xc`/`0x25` -> `OnToggleAlpha`, `0x6`/`0x7` -> `OnCancel`, `0xb` -> `OnBackspace`) and binds all named controls (`LabelLegend`, `TitleLabel`, `LabelText`, `ButtonCancel`, `ButtonBackspace`, `ButtonAlpha`, `SpaceButton`, `ButtonDone`, `bClear`, `ButtonDefault`, `LabelAlpha`).
 * 4. Resolves localized string entry `0x1fce0` via `m_pStrProvider` and binds click (`0x5`, `0x9`, `0x29`) and focus (`0x1d`, `0x1e`) handlers on every control button.
 * 5. Reads table `0x5f` from `g_pRules2DAHolder->m_p2daMgr->Get2DA(0x5f)` to determine `m_nCharCount` (defaulting to `72` if NULL), sets `m_nRowCount = m_nCharCount / 12`, and lays out `m_aCharButtons[0..m_nCharCount-1]` in a 12-column grid with x-step `rect.w + 1` and y-step `27`, cloning `m_btnAlphaTmpl`, setting each rect, registering `OnCharPress`, and calling `AddControl`.
 * 6. Finalizes layout, refreshes character labels and display text, and focuses `m_aCharButtons[0]`.
 * 
 * Compiler Codegen Notes:
 * - 27-state MSVC 7.1 C++ EH frame (`sub esp, 0x38`, `/G7` P4 tuning: shift-add `* 27`, `add reg, 1`).
 * - Passing `"lti_symbols"` implicitly via `const CResRef&` shares the `esp+0x1c` temporary slot with all 11 `CExoString` binding temporaries.
 * - Computing `nNewX` and `nNewY` into temporaries before storing `rect.x`/`rect.y` occupies all 7 registers under `/G7`, spilling loop counter `i` to `[esp+0x58]` (`+0x08`) and matching all 537 instructions identically.
 */

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nFlags;

    CExoString();
    CExoString(const char* szStr);
    ~CExoString();
};

struct CResRef {
    int32_t m_nData[4];
    CResRef(const char* szName);
};

struct CRect {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;

    inline CRect() : x(0), y(0), w(0), h(0) {}
};

struct CGuiKeyboard;
typedef void (*GuiEventHandler)(CGuiKeyboard*, void*);

struct CGuiControl {
    virtual ~CGuiControl();
    virtual void SetRect(const CRect* pRect); // +0x04

    CRect m_rect; // +0x04..+0x13

    void RegisterHandler(int32_t nEvent, CGuiKeyboard* pTarget, GuiEventHandler pfnHandler);
};

struct CGuiLabel {
    uint32_t m_data[0x7c]; // 0x1f0 bytes

    CGuiLabel();
    ~CGuiLabel();
};

struct CGuiButton : public CGuiControl {
    uint32_t m_data[0xac]; // 0x14 + 0x2b0 = 0x2c4 bytes

    CGuiButton();
    virtual ~CGuiButton();
    void CopyFrom(CGuiButton* pTemplate);
};

struct CStringTable {
    void SetContext();
};

struct CStrRefProvider {
    virtual CStringTable* GetEntry(uint32_t nStrRef); // +0x00
};

struct C2DARowInterface {
    virtual void V00();
    virtual void V04();
    virtual int32_t GetRowCount(); // +0x08
};

struct C2DA {
    uint32_t m_pad00[7];
    C2DARowInterface m_rows; // +0x1c
};

struct C2DAManager {
    C2DA* Get2DA(int32_t nTableId);
};

struct CRules2DAHolder {
    C2DAManager* m_p2daMgr; // +0x00
};

extern CRules2DAHolder* g_pRules2DAHolder;

struct CGuiPanel {
    uint32_t m_pad04[9];
    CStrRefProvider* m_pStrProvider; // +0x28
    uint32_t m_pad2c[0x2a];          // total 0xd4 with vtable

    CGuiPanel(uint32_t nArg);
    virtual ~CGuiPanel();

    void LoadLayout(const CResRef& rResRef);
    void RegisterPanelHandler(int32_t nEvent, CGuiKeyboard* pTarget, GuiEventHandler pfnHandler);
    void BindControl(void* pControl, const CExoString& sName, int32_t bFlag);
    void AddControl(CGuiButton* pControl);
    void FinalizeLayout();
    void SetFocusedControl(CGuiButton* pControl, int32_t nArg);
};

struct CGuiKeyboard : public CGuiPanel {
    CGuiLabel m_lblLegend;        // +0x00d4 (0x1f0)
    CGuiLabel m_lblTitle;         // +0x02c4 (0x1f0)
    CGuiLabel m_lblText;          // +0x04b4 (0x1f0)
    CGuiButton m_btnAlphaTmpl;    // +0x06a4 (0x2c4)
    CGuiButton m_aCharButtons[72];// +0x0968 (72 * 0x2c4 = 0xc720)
    CGuiButton m_btnSpace;        // +0xd088 (0x2c4)
    CGuiButton m_btnDone;         // +0xd34c (0x2c4)
    CGuiButton m_btnCancel;       // +0xd610 (0x2c4)
    CGuiButton m_btnDefault;      // +0xd8d4 (0x2c4)
    CGuiButton m_btnAlpha;        // +0xdb98 (0x2c4)
    CGuiButton m_btnBackspace;    // +0xde5c (0x2c4)
    CGuiButton m_btnClear;        // +0xe120 (0x2c4)
    CExoString m_sText;           // +0xe3e4 (0x0c)
    CExoString m_sDefaultText;    // +0xe3f0 (0x0c)
    int32_t m_nFieldE3FC;         // +0xe3fc
    int32_t m_nFieldE400;         // +0xe400
    int32_t m_nFieldE404;         // +0xe404
    int32_t m_nFieldE408;         // +0xe408
    int32_t m_nFieldE40C;         // +0xe40c
    int32_t m_nFieldE410;         // +0xe410
    int32_t m_nRowCount;          // +0xe414
    int32_t m_nCharCount;         // +0xe418

    CGuiKeyboard(uint32_t nArg);
    virtual ~CGuiKeyboard();

    void RefreshCharLabels();
    void UpdateDisplayText();

    static void OnToggleAlpha(CGuiKeyboard*, void*);
    static void OnCancel(CGuiKeyboard*, void*);
    static void OnBackspace(CGuiKeyboard*, void*);
    static void OnButtonFocusIn(CGuiKeyboard*, void*);
    static void OnButtonFocusOut(CGuiKeyboard*, void*);
    static void OnSpace(CGuiKeyboard*, void*);
    static void OnDone(CGuiKeyboard*, void*);
    static void OnClear(CGuiKeyboard*, void*);
    static void OnDefault(CGuiKeyboard*, void*);
    static void OnCharPress(CGuiKeyboard*, void*);
};

CGuiKeyboard::CGuiKeyboard(uint32_t nArg)
    : CGuiPanel(nArg) {
    CExoString sUnused;
    CRect rect;
    rect.h = 0;
    rect.w = 0;
    rect.y = 0;
    rect.x = 0;

    m_nFieldE40C = 0;
    m_nFieldE408 = 0;
    m_nFieldE400 = 0;
    m_nFieldE3FC = 0;
    m_nRowCount = 0;

    LoadLayout("lti_symbols");

    RegisterPanelHandler(0xc, this, OnToggleAlpha);
    RegisterPanelHandler(0x6, this, OnCancel);
    RegisterPanelHandler(0x7, this, OnCancel);
    RegisterPanelHandler(0xb, this, OnBackspace);

    BindControl(&m_lblLegend, "LabelLegend", 1);
    BindControl(&m_lblTitle, "TitleLabel", 1);
    BindControl(&m_lblText, "LabelText", 1);
    BindControl(&m_btnCancel, "ButtonCancel", 1);
    BindControl(&m_btnBackspace, "ButtonBackspace", 1);
    BindControl(&m_btnAlpha, "ButtonAlpha", 1);

    RegisterPanelHandler(0x25, this, OnToggleAlpha);

    m_btnCancel.RegisterHandler(0x5, this, OnCancel);
    m_btnCancel.RegisterHandler(0x29, this, OnCancel);
    m_btnCancel.RegisterHandler(0x1d, this, OnButtonFocusIn);
    m_btnCancel.RegisterHandler(0x1e, this, OnButtonFocusOut);

    m_btnBackspace.RegisterHandler(0x5, this, OnBackspace);
    m_btnBackspace.RegisterHandler(0x29, this, OnBackspace);
    m_btnBackspace.RegisterHandler(0x1d, this, OnButtonFocusIn);
    m_btnBackspace.RegisterHandler(0x1e, this, OnButtonFocusOut);

    m_btnAlpha.RegisterHandler(0x5, this, OnToggleAlpha);
    m_btnAlpha.RegisterHandler(0x29, this, OnToggleAlpha);
    m_btnAlpha.RegisterHandler(0x1d, this, OnButtonFocusIn);
    m_btnAlpha.RegisterHandler(0x1e, this, OnButtonFocusOut);

    m_pStrProvider->GetEntry(0x1fce0)->SetContext();

    BindControl(&m_btnSpace, "SpaceButton", 1);
    m_btnSpace.RegisterHandler(0x5, this, OnSpace);
    m_btnSpace.RegisterHandler(0x9, this, OnSpace);

    BindControl(&m_btnDone, "ButtonDone", 1);
    m_btnDone.RegisterHandler(0x5, this, OnDone);
    m_btnDone.RegisterHandler(0x9, this, OnDone);

    BindControl(&m_btnClear, "bClear", 1);
    m_btnClear.RegisterHandler(0x5, this, OnClear);
    m_btnClear.RegisterHandler(0x9, this, OnClear);

    BindControl(&m_btnDefault, "ButtonDefault", 1);
    m_btnDefault.RegisterHandler(0x5, this, OnDefault);
    m_btnDefault.RegisterHandler(0x9, this, OnDefault);

    m_btnSpace.RegisterHandler(0x29, this, OnSpace);
    m_btnSpace.RegisterHandler(0x1d, this, OnButtonFocusIn);
    m_btnSpace.RegisterHandler(0x1e, this, OnButtonFocusOut);

    m_btnDone.RegisterHandler(0x29, this, OnDone);
    m_btnDone.RegisterHandler(0x1d, this, OnButtonFocusIn);
    m_btnDone.RegisterHandler(0x1e, this, OnButtonFocusOut);

    m_btnClear.RegisterHandler(0x29, this, OnClear);
    m_btnClear.RegisterHandler(0x1d, this, OnButtonFocusIn);
    m_btnClear.RegisterHandler(0x1e, this, OnButtonFocusOut);

    m_btnDefault.RegisterHandler(0x29, this, OnDefault);
    m_btnDefault.RegisterHandler(0x1d, this, OnButtonFocusIn);
    m_btnDefault.RegisterHandler(0x1e, this, OnButtonFocusOut);

    BindControl(&m_btnAlphaTmpl, "LabelAlpha", 1);

    rect = m_btnAlphaTmpl.m_rect;
    int32_t nBaseX = rect.x;
    int32_t nBaseY = rect.y;

    C2DA* pSymbols2DA = g_pRules2DAHolder->m_p2daMgr->Get2DA(0x5f);
    if (pSymbols2DA == 0) {
        m_nCharCount = 0x48;
    } else {
        m_nCharCount = pSymbols2DA->m_rows.GetRowCount();
    }

    m_nRowCount = m_nCharCount / 12;

    for (int32_t i = 0; i < m_nCharCount; i++) {
        int32_t nNewX = nBaseX + (i % 12) * (rect.w + 1);
        int32_t nNewY = nBaseY + (i / 12) * 27;
        rect.x = nNewX;
        rect.y = nNewY;
        m_aCharButtons[i].CopyFrom(&m_btnAlphaTmpl);
        m_aCharButtons[i].SetRect(&rect);
        m_aCharButtons[i].RegisterHandler(0x5, this, OnCharPress);
        m_aCharButtons[i].RegisterHandler(0x9, this, OnCharPress);
        m_aCharButtons[i].RegisterHandler(0x29, this, OnCharPress);
        AddControl(&m_aCharButtons[i]);
    }

    FinalizeLayout();
    RefreshCharLabels();
    UpdateDisplayText();
    SetFocusedControl(&m_aCharButtons[0], 0);
}
