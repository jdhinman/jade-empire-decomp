// Function: je_render_005e7cf0
// Address:  0x005e7cf0 (13 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:38:13.120Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e7cf0
/*
 * Notes:
 * Add the ints at +0x88 and +0x80. Near-leaf in the D3D9 renderer. No allocation. Keep the field offsets and the stack cleanup. Sibling functions differ by a compare constant or a displacement.
 */

struct CSum { char m_pad[0x80]; int m_a; char m_gap[4]; int m_b; int Sum(); };
int CSum::Sum()
{
    return m_b + m_a;
}
