// Function: je_render_00600280
// Address:  0x00600280 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:26:05.504Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00600280
/*
 * Notes:
 * Zero the three words at +0x3A4, +0x3A2, and +0x3A0. Leaf or near-leaf in the D3D9 renderer. It does not allocate. Keep the original stack cleanup and the field offsets; neighboring functions differ by an immediate, a displacement, or which virtual slot they tail-call. A hook that pops the wrong number of arguments will desync the caller. Null is checked only where the original test is present.
 */

struct CWords {
    char m_pad[0x3a0];
    unsigned short m_w0, m_w1, m_w2;
    void Clear();
};
void CWords::Clear()
{
    m_w2 = 0;
    m_w1 = 0;
    m_w0 = 0;
}
