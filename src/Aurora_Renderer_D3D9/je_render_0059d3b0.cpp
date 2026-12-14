// Function: je_render_0059d3b0
// Address:  0x0059d3b0 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:35:07.266Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059d3b0
/*
 * Notes:
 * Return bit 1 of the dword at +0x12C. Near-leaf in the D3D9 renderer. No allocation. Keep the virtual slot and the immediate. Sibling functions use the same call with a different constant. A hook must not pop arguments this function leaves for the caller.
 */

struct CBits { char m_pad[0x12c]; unsigned int m_nFlags; int Bit1(); };
int CBits::Bit1()
{
    return (m_nFlags >> 1) & 1;
}
