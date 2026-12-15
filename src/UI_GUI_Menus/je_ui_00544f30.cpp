// Function: je_ui_00544f30
// Address:  0x00544f30 (389 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:48:51.962Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00544f30
/*
 * Notes:
 * CGuiCharacterSheetPanel::~CGuiCharacterSheetPanel() is the virtual destructor for a full-screen Aurora GUI menu panel (0x6038 bytes total), tearing down 20 embedded GUI sub-controls and handles in reverse declaration order before invoking the base `CGuiPanel::~CGuiPanel()` destructor.
 * 
 * Class & Member Layout:
 * - `CGuiPanel` base (+0x0000..+0x00d3, 0xd4 bytes): vtable pointer overwritten to `0x6fab20` on destructor entry; base destructor at `0x51e490`.
 * - `m_PrimaryList` (+0x00d4) and `m_SecondaryList` (+0x0620): two `CGuiListBox` controls (0x54c bytes each, destructor `0x523870`).
 * - `m_Label0`..`m_Label7` (+0x0b6c..+0x18fc): eight `CGuiLabel` controls (0x1f0 bytes each, destructor `0x513df0`).
 * - `m_Button0`..`m_Button5` (+0x1aec..+0x28c0): six `CGuiButton` controls (0x2c4 bytes each, destructor `0x517f60`).
 * - `m_StatusLabel` (+0x2b84): one `CGuiLabel` (0x1f0 bytes), followed by 0x0c bytes of POD fields/padding.
 * - `m_ModelViewport` (+0x2d80): 3D preview viewport control (0x32b0 bytes, destructor `0x5e5400`).
 * - `m_TimerHandle` (+0x6030, 4 bytes, destructor `0x459970`) and `m_StateHandle` (+0x6034, 4 bytes, destructor `0x457d60`).
 * 
 * Codegen Notes:
 * MSVC 7.1 `/EHsc` installs an SEH frame with 20 unwind states (`0x13` down to `0x00`, then `-1`), storing `this` at `[esp+0x04]` and stepping `BYTE PTR [esp+0x10]` before each member destructor call. All 20 controls are individual named members rather than C arrays (no `__ehvec_dtor`).
 */

class CGuiPanel {
public:
    virtual ~CGuiPanel();
    unsigned char m_pad04[0xd0];    // total 0xd4
};

class CGuiListBox {
public:
    ~CGuiListBox();
    unsigned char m_data[0x54c];
};

class CGuiLabel {
public:
    ~CGuiLabel();
    unsigned char m_data[0x1f0];
};

class CGuiButton {
public:
    ~CGuiButton();
    unsigned char m_data[0x2c4];
};

class CGuiModelViewport {
public:
    ~CGuiModelViewport();
    unsigned char m_data[0x32b0];
};

class CGuiTimerHandle {
public:
    ~CGuiTimerHandle();
    int m_nHandle;
};

class CGuiStateHandle {
public:
    ~CGuiStateHandle();
    int m_nHandle;
};

class CGuiCharacterSheetPanel : public CGuiPanel {
public:
    CGuiListBox m_PrimaryList;          // +0x00d4
    CGuiListBox m_SecondaryList;        // +0x0620
    CGuiLabel m_Label0;                 // +0x0b6c
    CGuiLabel m_Label1;                 // +0x0d5c
    CGuiLabel m_Label2;                 // +0x0f4c
    CGuiLabel m_Label3;                 // +0x113c
    CGuiLabel m_Label4;                 // +0x132c
    CGuiLabel m_Label5;                 // +0x151c
    CGuiLabel m_Label6;                 // +0x170c
    CGuiLabel m_Label7;                 // +0x18fc
    CGuiButton m_Button0;               // +0x1aec
    CGuiButton m_Button1;               // +0x1db0
    CGuiButton m_Button2;               // +0x2074
    CGuiButton m_Button3;               // +0x2338
    CGuiButton m_Button4;               // +0x25fc
    CGuiButton m_Button5;               // +0x28c0
    CGuiLabel m_StatusLabel;            // +0x2b84
    unsigned char m_pad2d74[0x0c];      // +0x2d74..+0x2d7f
    CGuiModelViewport m_ModelViewport;  // +0x2d80
    CGuiTimerHandle m_TimerHandle;      // +0x6030
    CGuiStateHandle m_StateHandle;      // +0x6034

    virtual ~CGuiCharacterSheetPanel();
};

CGuiCharacterSheetPanel::~CGuiCharacterSheetPanel() {
}
