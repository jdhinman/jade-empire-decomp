// Function: je_crt_00554090
// Address:  0x00554090 (252 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:30:48.424Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00554090
/*
 * Notes:
 * Destructor for a large derived GUI screen/panel inheriting from the 0xd4-byte base GUI panel (CBase) and embedding: a 0x1f0-byte header widget at +0xd4, an array of 13 interactive 0x2c4-byte buttons at +0x2c4 (destroyed via eh_vector_destructor_iterator), four additional 0x2c4-byte buttons (+0x26b8, +0x297c, +0x2c40, +0x2f04), two 0x1f0-byte display widgets (+0x31c8, +0x33b8), a 0x54c-byte scrollable list control at +0x35a8, and two final 0x1f0-byte widgets (+0x3af4, +0x3ce4). With an empty body, the compiler unwinds all members in reverse order (EH states 0xa down to 0) before invoking ~CBase().
 */

struct CWidget1F0 {
    char m_pad[0x1f0];
    ~CWidget1F0();
};

struct CButton2C4 {
    char m_pad[0x2c4];
    ~CButton2C4();
};

struct CList54C {
    char m_pad[0x54c];
    ~CList54C();
};

struct CBase {
    char m_pad[0xd4];
    ~CBase();
};

struct CDerived : public CBase {
    CWidget1F0 m_w0;
    CButton2C4 m_aButtons[13];
    CButton2C4 m_b0;
    CButton2C4 m_b1;
    CButton2C4 m_b2;
    CButton2C4 m_b3;
    CWidget1F0 m_w1;
    CWidget1F0 m_w2;
    CList54C m_l0;
    CWidget1F0 m_w3;
    CWidget1F0 m_w4;

    ~CDerived();
};

CDerived::~CDerived() {
}
