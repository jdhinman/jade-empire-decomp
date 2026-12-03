// Function: je_crt_0065db00
// Address:  0x0065db00 (249 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:56:07.638Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0065db00
/*
 * Notes:
 * Constructor for the engine resource manager (CExoResMan-style subsystem) invoked during startup. It initializes the timestamp/seed field at +0x24 to 1 and immediately overwrites it with the Windows GetTickCount() value. It then allocates three core internal helper structures via operator new: two 0x20-byte manager/table objects stored at +0x08 and +0x04, and a 0x10-byte helper object stored at +0x0C. After recording the constructor integer parameter at +0x10 (such as cache size or mode), it allocates a single zero-initialized byte at +0x00, clears +0x14 to zero, and calls the initialization routine at 0x0065C870. Modders instrumenting resource loading or memory budgets can inspect +0x04, +0x08, +0x0C, and +0x10 immediately after this constructor completes.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CObj20A {
    char m_pad[0x20];
    CObj20A();
};

struct CObj20B {
    char m_pad[0x20];
    CObj20B();
};

struct CObj10 {
    char m_pad[0x10];
    CObj10();
};

extern "C" __declspec(dllimport) uint32_t __stdcall GetTickCount();

struct CResMan {
    char* m_p00;
    CObj20B* m_p04;
    CObj20A* m_p08;
    CObj10* m_p0C;
    int32_t m_n10;
    int32_t m_n14;
    int32_t m_n18;
    int32_t m_n1C;
    int32_t m_n20;
    uint32_t m_n24;

    void Init();
    CResMan(int32_t nArg);
};

CResMan::CResMan(int32_t nArg) {
    m_n24 = 1;
    m_n24 = GetTickCount();
    m_p08 = new CObj20A();
    m_p04 = new CObj20B();
    m_p0C = new CObj10();
    m_n10 = nArg;
    m_p00 = new char(0);
    m_n14 = 0;
    Init();
}
