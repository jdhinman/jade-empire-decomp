// Function: je_crt_00575530
// Address:  0x00575530 (239 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:45:48.955Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00575530
/*
 * Notes:
 * This destructor tears down a composite UI panel derived from a 0xd4-byte base panel class. Its embedded child widget layout is completely mapped by the reverse destruction sequence: three 0x2c4-byte CWidgetA controls at +0xd4, +0x398, and +0x65c; three 0x1f0-byte CWidgetB controls at +0x920, +0xb10, and +0xd00; two 0x54c-byte CWidgetC controls at +0xef0 and +0x143c; two more 0x1f0-byte CWidgetB controls at +0x1988 and +0x1b78; and a final CWidgetD member at +0x1d68. Each member is unwound under structured exception handling (states 10 down to 0) before calling the base panel destructor at offset 0. Modders inspecting or extending this UI screen can use these exact offsets to locate each child widget instance.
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
    CWidgetA m_a1;
    CWidgetA m_a2;
    CWidgetA m_a3;
    CWidgetB m_b1;
    CWidgetB m_b2;
    CWidgetB m_b3;
    CWidgetC m_c1;
    CWidgetC m_c2;
    CWidgetB m_b4;
    CWidgetB m_b5;
    CWidgetD m_d1;

    ~CDerivedPanel();
};

CDerivedPanel::~CDerivedPanel() {
}
