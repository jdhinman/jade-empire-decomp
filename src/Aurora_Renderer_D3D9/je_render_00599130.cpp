// Function: je_render_00599130
// Address:  0x00599130 (13 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:38:07.220Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00599130
/*
 * Notes:
 * Return 1 when the int at +0xA8 equals 2. Near-leaf in the D3D9 renderer. No allocation. Keep the field offsets and the stack cleanup. Sibling functions differ by a compare constant or a displacement.
 */

struct CMode { char m_pad[0xa8]; int m_n; int Is2(); };
int CMode::Is2()
{
    return m_n == 2;
}
