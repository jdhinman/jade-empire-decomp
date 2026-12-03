// Function: je_crt_00576110
// Address:  0x00576110 (239 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:46:32.296Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00576110
/*
 * Notes:
 * This destructor tears down a composite UI screen derived from a 0xd4-byte base panel class. Its embedded child widgets are destroyed in reverse order under structured exception handling (states 10 down to 0): a 0x1f0-byte CWidgetB at +0xd4, two 0x54c-byte CWidgetC controls at +0x2c4 and +0x810, two 0x1f0-byte CWidgetB controls at +0xd5c and +0xf4c, three 0x2c4-byte CWidgetA controls at +0x113c, +0x1400, and +0x16c4, two more 0x1f0-byte CWidgetB controls at +0x1988 and +0x1b78, and a final CWidgetD member at +0x1d68, followed by the base panel destructor at offset 0. Modders working with UI panel memory layouts can use these exact offsets to identify every embedded control.
 */

struct CBasePanel {
    char m_pad[0xd4];
    ~CBasePanel();
};

struct CWidgetA {
    char m_pad[0x2c4];
    ~CWidgetA();
};

struct CWidgetB {
    char m_pad[0x1f0];
    ~CWidgetB();
};

struct CWidgetC {
    char m_pad[0x54c];
    ~CWidgetC();
};

struct CWidgetD {
    char m_pad[0x10];
    ~CWidgetD();
};

struct CDerivedPanel : public CBasePanel {
    CWidgetB m_b1;
    CWidgetC m_c1;
    CWidgetC m_c2;
    CWidgetB m_b2;
    CWidgetB m_b3;
    CWidgetA m_a1;
    CWidgetA m_a2;
    CWidgetA m_a3;
    CWidgetB m_b4;
    CWidgetB m_b5;
    CWidgetD m_d1;

    ~CDerivedPanel();
};

CDerivedPanel::~CDerivedPanel() {
}
