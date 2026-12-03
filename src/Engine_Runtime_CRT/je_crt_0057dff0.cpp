// Function: je_crt_0057dff0
// Address:  0x0057dff0 (255 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:16:22.107Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057dff0
/*
 * Notes:
 * Destructor for a derived GUI screen/panel inheriting from the 0xd4-byte base GUI panel (CBase) and embedding 12 child controls: five 0x1f0-byte label/display widgets (+0xd4, +0x2c4, +0x4b4, +0x6a4, +0x894), four 0x22c-byte interactive controls (+0xa84, +0xcb0, +0xedc, +0x1108), and three additional 0x1f0-byte display widgets (+0x1334, +0x1524, +0x1714). With an empty body, the compiler unwinds all 12 child widgets in reverse order (EH states 0xb down to 0) before invoking ~CBase().
 */

struct CWidget1F0 {
    char m_pad[0x1f0];
    ~CWidget1F0();
};

struct CControl22C {
    char m_pad[0x22c];
    ~CControl22C();
};

struct CBase {
    char m_pad[0xd4];
    ~CBase();
};

struct CDerived : public CBase {
    CWidget1F0 m_w0;
    CWidget1F0 m_w1;
    CWidget1F0 m_w2;
    CWidget1F0 m_w3;
    CWidget1F0 m_w4;
    CControl22C m_c0;
    CControl22C m_c1;
    CControl22C m_c2;
    CControl22C m_c3;
    CWidget1F0 m_w5;
    CWidget1F0 m_w6;
    CWidget1F0 m_w7;

    ~CDerived();
};

CDerived::~CDerived() {
}
