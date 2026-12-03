// Function: je_crt_005644f0
// Address:  0x005644f0 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:24:58.352Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005644f0
/*
 * Notes:
 * CGuiPanelA10::~CGuiPanelA10 is the non-virtual destructor for a 0xcd4-byte GUI panel derived from the 0xd4-byte base panel CGuiBase. It installs an EH frame starting at state 4 and unwinds five embedded member subobjects in reverse construction order while stepping the EH state byte from 3 down to 0: a 0x2c4-byte GUI sub-widget at +0xa10, an embedded 0x54c-byte CGuiDialogPanel at +0x4c4, two 0x1f0-byte GUI sub-widgets at +0x2d4 and +0xe4, and a 12-byte CExoString at +0xd8. It then resets the EH state to -1 and invokes the base destructor CGuiBase::~CGuiBase. Modders examining this panel's memory layout can locate its embedded dialog and child widgets directly at these offsets.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CGuiBase {
public:
    ~CGuiBase();
    uint8_t m_pad00[0xd4];
};

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    ~CExoString();
};

class CGuiSub1F0 {
public:
    uint8_t m_pad00[0x1f0];
    ~CGuiSub1F0();
};

class CGuiDialogPanel {
public:
    uint8_t m_pad00[0x54c];
    ~CGuiDialogPanel();
};

class CGuiSub2C4 {
public:
    uint8_t m_pad00[0x2c4];
    ~CGuiSub2C4();
};

class CGuiPanelA10 : public CGuiBase {
public:
    uint32_t m_padD4;
    CExoString m_sD8;
    CGuiSub1F0 m_subE4;
    CGuiSub1F0 m_sub2D4;
    CGuiDialogPanel m_sub4C4;
    CGuiSub2C4 m_subA10;

    ~CGuiPanelA10();
};

CGuiPanelA10::~CGuiPanelA10() {
}
