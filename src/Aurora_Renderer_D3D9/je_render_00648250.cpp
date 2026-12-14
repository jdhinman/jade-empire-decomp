// Function: je_render_00648250
// Address:  0x00648250 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:26:06.143Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00648250
/*
 * Notes:
 * Call the argument with the ints at +4 and +0xC and two zeros. Leaf or near-leaf in the D3D9 renderer. It does not allocate. Keep the original stack cleanup and the field offsets; neighboring functions differ by an immediate, a displacement, or which virtual slot they tail-call. A hook that pops the wrong number of arguments will desync the caller. Null is checked only where the original test is present.
 */

struct COther { void Method(int a, int b, int c, int d); };
struct CHost {
    char m_pad[4];
    int m_nA;
    int m_skip;
    int m_nB;
    void Run(COther* pOther);
};
void CHost::Run(COther* pOther)
{
    pOther->Method(m_nA, m_nB, 0, 0);
}
