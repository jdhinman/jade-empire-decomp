// Function: je_render_005d6290
// Address:  0x005d6290 (13 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:38:11.985Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d6290
/*
 * Notes:
 * Return this plus index times 12. Near-leaf in the D3D9 renderer. No allocation. Keep the field offsets and the stack cleanup. Sibling functions differ by a compare constant or a displacement.
 */

struct CRow { int m_a, m_b, m_c; };
struct CHost { CRow m_rows[1]; CRow* At(int nIndex); };
CRow* CHost::At(int nIndex)
{
    return &m_rows[nIndex];
}
