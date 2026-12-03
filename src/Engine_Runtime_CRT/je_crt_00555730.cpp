// Function: je_crt_00555730
// Address:  0x00555730 (263 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T09:51:18.591Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00555730
/*
 * Notes:
 * Destructor for a large composite UI/dialog panel or screen controller class derived from a 0xd8-byte base (destroyed via je_crt_0051e490). In its body, it checks the owned heap buffer pointer at offset +0x1e90 and frees it through operator delete (je_crt_006b2306) if non-null. It then tears down 11 embedded child widget/control subobjects in reverse declaration order with exception-handling unwind states 0xb down to 0x0: six 0x1f0-byte controls at +0x1c98, +0x1aa8, +0x18b8, +0x16c8, +0x14d8, and +0x12e8 (destroyed via je_game_00513df0), two 0x54c-byte controls at +0xd9c and +0x850 (je_crt_00523870), one more 0x1f0-byte control at +0x660 (je_game_00513df0), and two 0x2c4-byte controls at +0x39c and +0xd8 (je_crt_00517f60), before invoking the base destructor. Modders extending or inspecting this panel layout can rely on these exact field boundaries and ownership of the +0x1e90 buffer.
 */

struct CBase {
    char m_pad[0xd8];
    ~CBase();
};

struct CMemA {
    char m_pad[0x2c4];
    ~CMemA();
};

struct CMemB {
    char m_pad[0x1f0];
    ~CMemB();
};

struct CMemC {
    char m_pad[0x54c];
    ~CMemC();
};

struct CDerived : public CBase {
    CMemA m_a0;
    CMemA m_a1;
    CMemB m_b0;
    CMemC m_c0;
    CMemC m_c1;
    CMemB m_b1;
    CMemB m_b2;
    CMemB m_b3;
    CMemB m_b4;
    CMemB m_b5;
    CMemB m_b6;
    char m_pad1E88[0x8];
    char* m_pData;

    ~CDerived();
};

CDerived::~CDerived() {
    if (m_pData != 0) {
        delete[] m_pData;
    }
}
