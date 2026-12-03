// Function: je_crt_00576b30
// Address:  0x00576b30 (255 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:15:34.796Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00576b30
/*
 * Notes:
 * Destructor for a derived GUI screen/panel inheriting from the 0xd4-byte base GUI panel (CBase) and embedding 12 child controls: three 0x2c4-byte buttons (+0xd4, +0x398, +0x65c), three 0x1f0-byte label/display widgets (+0x920, +0xb10, +0xd00), two 0x54c-byte scrollable list/panel controls (+0xef0, +0x143c), three more 0x1f0-byte widgets (+0x1988, +0x1b78, +0x1d68), and a helper object at +0x1f58. With an empty body, the compiler unwinds all 12 members in reverse order (EH states 0xb down to 0) before calling ~CBase().
 */

struct CButton2C4 {
    char m_pad[0x2c4];
    ~CButton2C4();
};

struct CWidget1F0 {
    char m_pad[0x1f0];
    ~CWidget1F0();
};

struct CList54C {
    char m_pad[0x54c];
    ~CList54C();
};

struct CTail {
    char m_pad[0x10];
    ~CTail();
};

struct CBase {
    char m_pad[0xd4];
    ~CBase();
};

struct CDerived : public CBase {
    CButton2C4 m_b0;
    CButton2C4 m_b1;
    CButton2C4 m_b2;
    CWidget1F0 m_w0;
    CWidget1F0 m_w1;
    CWidget1F0 m_w2;
    CList54C m_l0;
    CList54C m_l1;
    CWidget1F0 m_w3;
    CWidget1F0 m_w4;
    CWidget1F0 m_w5;
    CTail m_tail;

    ~CDerived();
};

CDerived::~CDerived() {
}
