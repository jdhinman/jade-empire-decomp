// Function: je_render_005990b0
// Address:  0x005990b0 (13 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:38:06.004Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005990b0
/*
 * Notes:
 * Return 1 when the int at +0xA8 equals 1. Near-leaf in the D3D9 renderer. No allocation. Keep the field offsets and the stack cleanup. Sibling functions differ by a compare constant or a displacement.
 */

struct CMode { char m_pad[0xa8]; int m_n; int Is1(); };
int CMode::Is1()
{
    return m_n == 1;
}
