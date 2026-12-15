// Function: je_render_00559db0
// Address:  0x00559db0 (351 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:02:45.864Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00559db0
/*
 * Notes:
 * Destructor for a complex GUI options/settings screen class (CGuiOptionsScreen::~CGuiOptionsScreen) in the Aurora GUI subsystem, invoked by its scalar deleting destructor.
 * 
 * Role & Layout:
 * Inherits from CGuiScreenBase (size 0xd4) and embeds 18 non-trivial member subobjects destroyed in reverse declaration order:
 * - +0x00d4, +0x0620: two CGuiPanelBase widgets (0x54c bytes each)
 * - +0x0b6c..+0x151c: six CGuiControlBase widgets (0x1f0 bytes each)
 * - +0x170c: first CGuiSliderBase widget (0x2c4 bytes), followed by a 4-byte scalar field (m_nSelectedTab) at +0x19d0
 * - +0x19d4..+0x2220: four more CGuiSliderBase widgets (0x2c4 bytes each)
 * - +0x24e4..+0x28c4: three CGuiControlBase widgets (0x1f0 bytes each)
 * - +0x2ab4, +0x2ac0: two 12-byte CExoString title/description fields
 * 
 * Behavior & Side Effects:
 * Has an empty body (no explicit vtable write), sequentially invoking the destructors of both CExoStrings, all 16 embedded GUI widgets, and finally the CGuiScreenBase base class.
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /EHsc) emits an SEH unwind frame starting at state 0x11 (17) and decrementing by 1 before each member destructor down to 0, then -1 before ~CGuiScreenBase(). Because the destructor body is empty, no additional body unwind state is emitted.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nUnk;

    ~CExoString();
};

class CGuiControlBase {
public:
    ~CGuiControlBase();
    unsigned char m_pad[0x1f0];
};

class CGuiSliderBase {
public:
    ~CGuiSliderBase();
    unsigned char m_pad[0x2c4];
};

class CGuiPanelBase {
public:
    ~CGuiPanelBase();
    unsigned char m_pad[0x54c];
};

class CGuiScreenBase {
public:
    ~CGuiScreenBase();
    unsigned char m_pad[0xd4];
};

class CGuiOptionsScreen : public CGuiScreenBase {
public:
    ~CGuiOptionsScreen();

    CGuiPanelBase m_panelLeft;
    CGuiPanelBase m_panelRight;
    CGuiControlBase m_btnCategory0;
    CGuiControlBase m_btnCategory1;
    CGuiControlBase m_btnCategory2;
    CGuiControlBase m_btnCategory3;
    CGuiControlBase m_btnCategory4;
    CGuiControlBase m_btnCategory5;
    CGuiSliderBase m_sliderMaster;
    int m_nSelectedTab;
    CGuiSliderBase m_sliderMusic;
    CGuiSliderBase m_sliderVoice;
    CGuiSliderBase m_sliderEffects;
    CGuiSliderBase m_sliderBrightness;
    CGuiControlBase m_btnAccept;
    CGuiControlBase m_btnDefaults;
    CGuiControlBase m_btnCancel;
    CExoString m_sTitle;
    CExoString m_sDescription;
};

CGuiOptionsScreen::~CGuiOptionsScreen() {
}
