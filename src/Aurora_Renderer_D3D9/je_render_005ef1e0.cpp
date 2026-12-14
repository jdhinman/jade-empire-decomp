// Function: je_render_005ef1e0
// Address:  0x005ef1e0 (13 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:38:15.461Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ef1e0
/*
 * Notes:
 * Add the ints at +0x418 and +0x40C. Near-leaf in the D3D9 renderer. No allocation. Keep the field offsets and the stack cleanup. Sibling functions differ by a compare constant or a displacement.
 */

struct CSum { char m_pad[0x40c]; int m_a; char m_gap[8]; int m_b; int Sum(); };
int CSum::Sum()
{
    return m_b + m_a;
}
