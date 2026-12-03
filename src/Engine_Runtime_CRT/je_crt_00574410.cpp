// Function: je_crt_00574410
// Address:  0x00574410 (287 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:21:13.749Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00574410
/*
 * Notes:
 * Destructor for a complex GUI menu panel derived from the 0xd4-byte CBasePanel. It unwinds and destroys fourteen embedded controls and helper subobjects in reverse order: two 4-byte helper/listener members (+0x22F4, +0x22F0), five 0x2C4-byte widget controls (+0x202C, +0x1D68, +0x1AA4, +0x17E0, +0x151C), four 0x1F0-byte widget controls (+0x132C, +0x113C, +0x0F4C, +0x0D5C), two 0x54C-byte list/compound widgets (+0x0810, +0x02C4), one 0x1F0-byte widget (+0x00D4), and finally CBasePanel (0x0051E490). UI modders inspecting this menu screen in memory can use this complete control offset map up to +0x22F8.
 */

typedef int int32_t;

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

struct CSmall4 {
    int32_t m_n00;
    ~CSmall4();
};

struct CSmall4B {
    int32_t m_n00;
    ~CSmall4B();
};

struct CMenuPanel : public CBasePanel {
    CWidgetB m_w00D4;
    CWidgetC m_w02C4;
    CWidgetC m_w0810;
    CWidgetB m_w0D5C;
    CWidgetB m_w0F4C;
    CWidgetB m_w113C;
    CWidgetB m_w132C;
    CWidgetA m_w151C;
    CWidgetA m_w17E0;
    CWidgetA m_w1AA4;
    CWidgetA m_w1D68;
    CWidgetA m_w202C;
    CSmall4 m_s22F0;
    CSmall4B m_s22F4;

    ~CMenuPanel();
};

CMenuPanel::~CMenuPanel() {
}
