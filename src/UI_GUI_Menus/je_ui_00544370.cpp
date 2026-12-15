// Function: je_ui_00544370
// Address:  0x00544370 (418 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:24:16.992Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00544370
/*
 * Notes:
 * CSWGuiKbMsConfig::~CSWGuiKbMsConfig() is the virtual destructor for the Keyboard/Mouse Configuration GUI panel (loaded from the "lti_kbms_cfg" layout, vtable 0x6faab0) in the UI_GUI_Menus subsystem. It uses __thiscall (this in ECX, no stack arguments).
 * 
 * Class layout and subobject offsets:
 * - 0x0000 (0x00d4 bytes): CGuiPanel base class (~CGuiPanel).
 * - 0x00d4 (0x054c bytes): CGuiListBox m_lstAction ("ListBoxAction").
 * - 0x0620 (2 x 0x054c bytes): CGuiListBox m_lstKeys[2] ("ListBoxKey1", "ListBoxKey2"), destroyed via __ehvec_dtor.
 * - 0x10b8..0x2038 (9 x 0x01f0 bytes): Nine CGuiLabel controls (m_lblBG, m_lblAction, m_lblKey1, m_lblKey2, m_lblTitle, m_lblDirections, m_lblKeyBindPrompt, m_lblCategory, m_lblStatus).
 * - 0x2228..0x2ffc (6 x 0x02c4 bytes): Six CGuiButton controls (m_btnAccept, m_btnCancel, m_btnDefault, m_btnClear, m_btnBind1, m_btnBind2).
 * - 0x32c0 (0x01f0 bytes): CGuiLabel m_lblOverlay, followed by 0x10 bytes of POD fields.
 * - 0x34c0 (0x32b0 bytes): CKeyBindConfig m_keyBindConfig.
 * - 0x6770 (0x0004 bytes): CGuiInputCapture m_inputCapture.
 * - 0x6774 (0x0004 bytes): CGuiEventFilter m_eventFilter.
 * 
 * Codegen notes:
 * MSVC 7.1 (/O2 /EHsc) installs an x86 SEH frame, resets the vtable pointer to 0x6faab0, unwinds all 21 subobject states (0x14 down to 0x0, using __ehvec_dtor for the 2-element CGuiListBox array at +0x620), sets EH state to -1, invokes CGuiPanel::~CGuiPanel(), and restores fs:[0].
 */

class CGuiPanel {
public:
    virtual ~CGuiPanel();
    unsigned char m_pad[0xd0];
};

class CGuiListBox {
public:
    ~CGuiListBox();
    unsigned char m_pad[0x54c];
};

class CGuiLabel {
public:
    ~CGuiLabel();
    unsigned char m_pad[0x1f0];
};

class CGuiButton {
public:
    ~CGuiButton();
    unsigned char m_pad[0x2c4];
};

class CKeyBindConfig {
public:
    ~CKeyBindConfig();
    unsigned char m_pad[0x32b0];
};

class CGuiInputCapture {
public:
    ~CGuiInputCapture();
    unsigned char m_pad[0x4];
};

class CGuiEventFilter {
public:
    ~CGuiEventFilter();
    unsigned char m_pad[0x4];
};

class CSWGuiKbMsConfig : public CGuiPanel {
public:
    virtual ~CSWGuiKbMsConfig();

    CGuiListBox m_lstAction;
    CGuiListBox m_lstKeys[2];
    CGuiLabel m_lblBG;
    CGuiLabel m_lblAction;
    CGuiLabel m_lblKey1;
    CGuiLabel m_lblKey2;
    CGuiLabel m_lblTitle;
    CGuiLabel m_lblDirections;
    CGuiLabel m_lblKeyBindPrompt;
    CGuiLabel m_lblCategory;
    CGuiLabel m_lblStatus;
    CGuiButton m_btnAccept;
    CGuiButton m_btnCancel;
    CGuiButton m_btnDefault;
    CGuiButton m_btnClear;
    CGuiButton m_btnBind1;
    CGuiButton m_btnBind2;
    CGuiLabel m_lblOverlay;
    unsigned char m_pad34b0[0x10];
    CKeyBindConfig m_keyBindConfig;
    CGuiInputCapture m_inputCapture;
    CGuiEventFilter m_eventFilter;
};

CSWGuiKbMsConfig::~CSWGuiKbMsConfig() {
}
