// Function: je_render_005b4a50
// Address:  0x005b4a50 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:35:09.062Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b4a50
/*
 * Notes:
 * Clear the bits at +0x14 named by the argument. Near-leaf in the D3D9 renderer. No allocation. Keep the virtual slot and the immediate. Sibling functions use the same call with a different constant. A hook must not pop arguments this function leaves for the caller.
 */

struct CMask { char m_pad[0x14]; unsigned int m_nBits; void Clear(unsigned int nMask); };
void CMask::Clear(unsigned int nMask)
{
    m_nBits &= ~nMask;
}
