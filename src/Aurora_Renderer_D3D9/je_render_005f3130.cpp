// Function: je_render_005f3130
// Address:  0x005f3130 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:26:00.659Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f3130
/*
 * Notes:
 * Store both arguments at +0x844 and the next int. Leaf or near-leaf in the D3D9 renderer. It does not allocate. Keep the original stack cleanup and the field offsets; neighboring functions differ by an immediate, a displacement, or which virtual slot they tail-call. A hook that pops the wrong number of arguments will desync the caller. Null is checked only where the original test is present.
 */

struct CPair {
    char m_pad[0x844];
    int m_nA;
    int m_nB;
    void Set(int nA, int nB);
};
void CPair::Set(int nA, int nB)
{
    m_nA = nA;
    m_nB = nB;
}
