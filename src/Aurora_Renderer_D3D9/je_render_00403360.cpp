// Function: je_render_00403360
// Address:  0x00403360 (13 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:38:02.376Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00403360
/*
 * Notes:
 * Zero three ints and return this. Near-leaf in the D3D9 renderer. No allocation. Keep the field offsets and the stack cleanup. Sibling functions differ by a compare constant or a displacement.
 */

struct CThree { int m_a, m_b, m_c; CThree* Clear(); };
CThree* CThree::Clear()
{
    m_a = 0;
    m_b = 0;
    m_c = 0;
    return this;
}
