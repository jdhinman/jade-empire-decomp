// Function: je_render_00614a30
// Address:  0x00614a30 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:35:05.475Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00614a30
/*
 * Notes:
 * Zero the ints at +4, +8, and 0. Near-leaf in the D3D9 renderer. No allocation. Keep the virtual slot and the immediate. Sibling functions use the same call with a different constant. A hook must not pop arguments this function leaves for the caller.
 */

struct CThree { int m_a, m_b, m_c; void Clear(); };
void CThree::Clear()
{
    m_b = 0;
    m_c = 0;
    m_a = 0;
}
