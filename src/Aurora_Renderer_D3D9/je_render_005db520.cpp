// Function: je_render_005db520
// Address:  0x005db520 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:26:12.681Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005db520
/*
 * Notes:
 * Virtual +0x3C with the argument, two zeros, and the ints at +8 and +0xC. Leaf or near-leaf in the D3D9 renderer. It does not allocate. Keep the original stack cleanup and the field offsets; neighboring functions differ by an immediate, a displacement, or which virtual slot they tail-call. A hook that pops the wrong number of arguments will desync the caller. Null is checked only where the original test is present.
 */

struct CSelf {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void Dispatch(int a, int b, int c, int d, int e);
};
struct CHost : CSelf {
    int m_skip;
    int m_nA;
    int m_nB;
    void Run(int n);
};
void CHost::Run(int n)
{
    Dispatch(n, 0, 0, m_nA, m_nB);
}
