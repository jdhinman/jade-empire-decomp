// Function: je_game_00590a90
// Address:  0x00590a90 (582 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T04:17:50.229Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00590a90
/*
 * Notes:
 * CGuiConfirmDialog::CGuiConfirmDialog (VA 0x00590a90, BioWare_GameLogic.cpp) constructs a two-button confirmation dialog derived from CGuiPanelBase (0xd4 bytes) containing a prompt CGuiLabel at +0xd4 (0x1f0 bytes), two CGuiButton controls at +0x2c4 and +0x588 (0x2c4 bytes each), and an auxiliary subobject at +0x84c.
 * 
 * Layout and dynamic button centering: loads the panel layout via implicit CResRef conversion, binds the prompt label and both buttons with flag 1, then measures each button text width via m_text.GetTextWidth(1) (+0x230 inside each button) and adds 14 pixels of padding.
 * 
 * Horizontal positioning: computes nStartX = (628 - nCancelWidth - nOkWidth) / 2 (centering both buttons with a 12-pixel gap inside a 640-pixel-wide dialog), updates local copies of each button CGuiRect (+0x04), places the second button at nStartX + nOkWidth + 12, and applies both rectangles via virtual SetRect (vtable slot +0x04).
 * 
 * Event wiring: registers event IDs 5 (click) and 0x29 (hover/focus) on both buttons, assigns initial focus to the primary button at +0x2c4, registers panel-level cancel event ID 6, and calls InitializeControls(). Modders altering button labels or dialog width should note the hardcoded 628px (0x274) inner width and 14px text padding.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CResRef {
public:
    uint32_t m_data[4];
    CResRef(const char* szResRef);
};

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString(const char* szText);
    ~CExoString();
};

struct CGuiRect {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
};

class CGuiText {
public:
    int32_t GetTextWidth(int32_t bFlag);
};

class CGuiLabel {
public:
    uint8_t m_data[0x1f0];
    CGuiLabel();
    ~CGuiLabel();
};

class CGuiButton {
public:
    CGuiRect m_rect;           // 0x04..0x13
    uint8_t m_pad14[0x21c];    // 0x14..0x22f
    CGuiText m_text;           // 0x230
    uint8_t m_pad234[0x90];    // 0x234..0x2c3 (total 0x2c4)

    CGuiButton();
    virtual ~CGuiButton();
    virtual void SetRect(const CGuiRect& rect); // +0x04

    void RegisterCallback(int32_t nEventId, void* pTarget, void (*pfnCallback)());
};

class CSubObject {
public:
    uint8_t m_data[0x10];
    CSubObject();
    ~CSubObject();
};

class CGuiPanelBase {
public:
    uint8_t m_baseData[0xd0];

    CGuiPanelBase(void* pParent);
    virtual ~CGuiPanelBase();

    void LoadLayout(const CResRef& resRef);
    void BindControl(void* pControl, const CExoString& sName, int32_t bFlag);
    void SetFocusControl(void* pControl, int32_t bFlag);
    void RegisterCallback(int32_t nEventId, void* pTarget, void (*pfnCallback)());
    void InitializeControls();
};

extern void OnOkClick();
extern void OnOkHover();
extern void OnCancelClick();
extern void OnCancelHover();
extern void OnPanelCancel();

class CGuiConfirmDialog : public CGuiPanelBase {
public:
    CGuiLabel m_lblPrompt;     // 0x00d4..0x02c3
    CGuiButton m_btnOk;        // 0x02c4..0x0587
    CGuiButton m_btnCancel;    // 0x0588..0x084b
    CSubObject m_sub84C;       // 0x084c

    CGuiConfirmDialog(void* pParent);
    virtual ~CGuiConfirmDialog();
};

CGuiConfirmDialog::CGuiConfirmDialog(void* pParent)
    : CGuiPanelBase(pParent)
    , m_lblPrompt()
    , m_btnOk()
    , m_btnCancel()
    , m_sub84C()
{
    LoadLayout("gui_confirm");
    BindControl(&m_lblPrompt, "lbl_prompt", 1);
    BindControl(&m_btnOk, "btn_ok", 1);
    BindControl(&m_btnCancel, "btn_cancel", 1);

    int32_t nOkWidth = m_btnOk.m_text.GetTextWidth(1) + 14;
    int32_t nCancelWidth = m_btnCancel.m_text.GetTextWidth(1) + 14;
    int32_t nStartX = (0x274 - nCancelWidth - nOkWidth) / 2;

    CGuiRect rectOk = m_btnOk.m_rect;
    CGuiRect rectCancel = m_btnCancel.m_rect;

    rectOk.x = nStartX;
    rectOk.w = nOkWidth;
    rectCancel.x = nStartX + nOkWidth + 12;
    rectCancel.w = nCancelWidth;

    m_btnOk.SetRect(rectOk);
    m_btnCancel.SetRect(rectCancel);

    m_btnOk.RegisterCallback(5, this, OnOkClick);
    m_btnOk.RegisterCallback(0x29, this, OnOkHover);
    m_btnCancel.RegisterCallback(5, this, OnCancelClick);
    m_btnCancel.RegisterCallback(0x29, this, OnCancelHover);
    SetFocusControl(&m_btnOk, 0);
    RegisterCallback(6, this, OnPanelCancel);
    InitializeControls();
}
