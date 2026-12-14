// Function: je_render_005dbe70
// Address:  0x005dbe70 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:26:04.901Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dbe70
/*
 * Notes:
 * Store a byte, an int, and a byte at +0x10, +0x14, and +0x18. Leaf or near-leaf in the D3D9 renderer. It does not allocate. Keep the original stack cleanup and the field offsets; neighboring functions differ by an immediate, a displacement, or which virtual slot they tail-call. A hook that pops the wrong number of arguments will desync the caller. Null is checked only where the original test is present.
 */

struct CPack {
    char m_pad[0x10];
    unsigned char m_nA;
    char m_gap[3];
    int m_nB;
    unsigned char m_nC;
    void Set(unsigned char nA, int nB, unsigned char nC);
};
void CPack::Set(unsigned char nA, int nB, unsigned char nC)
{
    m_nA = nA;
    m_nB = nB;
    m_nC = nC;
}
