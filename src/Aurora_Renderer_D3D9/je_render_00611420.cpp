// Function: je_render_00611420
// Address:  0x00611420 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:35:04.880Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00611420
/*
 * Notes:
 * Zero the ints at +0x24 and +0x28 and return this. Near-leaf in the D3D9 renderer. No allocation. Keep the virtual slot and the immediate. Sibling functions use the same call with a different constant. A hook must not pop arguments this function leaves for the caller.
 */

struct CPair { char m_pad[0x24]; int m_a; int m_b; CPair* Clear(); };
CPair* CPair::Clear()
{
    m_a = 0;
    m_b = 0;
    return this;
}
