// Function: je_render_005b4c50
// Address:  0x005b4c50 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:26:11.562Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b4c50
/*
 * Notes:
 * Shift the int at +0x288 into +0x28C and store the argument. Leaf or near-leaf in the D3D9 renderer. It does not allocate. Keep the original stack cleanup and the field offsets; neighboring functions differ by an immediate, a displacement, or which virtual slot they tail-call. A hook that pops the wrong number of arguments will desync the caller. Null is checked only where the original test is present.
 */

struct CHist {
    char m_pad[0x288];
    int m_nCur;
    int m_nPrev;
    void Push(int n);
};
void CHist::Push(int n)
{
    m_nPrev = m_nCur;
    m_nCur = n;
}
