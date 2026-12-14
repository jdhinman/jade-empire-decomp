// Function: je_render_005b4bf0
// Address:  0x005b4bf0 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:35:09.650Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b4bf0
/*
 * Notes:
 * OR bit 2 into the byte at +0x50 of the object at +0x44. Near-leaf in the D3D9 renderer. No allocation. Keep the virtual slot and the immediate. Sibling functions use the same call with a different constant. A hook must not pop arguments this function leaves for the caller.
 */

struct CInner { char m_pad[0x50]; unsigned char m_nFlags; };
struct CHost { char m_pad[0x44]; CInner* m_p; void Mark(); };
void CHost::Mark()
{
    if (m_p)
        m_p->m_nFlags |= 4;
}
