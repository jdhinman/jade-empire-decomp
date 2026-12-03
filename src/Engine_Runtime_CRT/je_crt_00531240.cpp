// Function: je_crt_00531240
// Address:  0x00531240 (255 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:14:42.813Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00531240
/*
 * Notes:
 * Destructor for a derived GUI screen/dialog inheriting from the 0xd4-byte base GUI panel (CBase) and embedding 12 child members: three 0x1f0-byte display/text widgets (+0xd4, +0x2c4, +0x4b4), six 0x2c4-byte interactive button/control widgets (+0x6a4, +0x968, +0xc2c, +0xef0, +0x11b4, +0x1478), two 0x0c-byte CExoString fields (+0x173c, +0x1748), and a helper object at +0x1774. Because the body is empty, the compiler emits sequential EH-guarded destructor calls in reverse declaration order (EH states 0xb down to 0) before invoking ~CBase().
 */

struct CWidget1F0 {
    char m_pad[0x1f0];
    ~CWidget1F0();
};

struct CButton2C4 {
    char m_pad[0x2c4];
    ~CButton2C4();
};

struct CExoString {
    char m_pad[0x0c];
    ~CExoString();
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
    CWidget1F0 m_w0;
    CWidget1F0 m_w1;
    CWidget1F0 m_w2;
    CButton2C4 m_b0;
    CButton2C4 m_b1;
    CButton2C4 m_b2;
    CButton2C4 m_b3;
    CButton2C4 m_b4;
    CButton2C4 m_b5;
    CExoString m_s0;
    CExoString m_s1;
    char m_pad1754[0x1774 - 0x1754];
    CTail m_tail;

    ~CDerived();
};

CDerived::~CDerived() {
}
