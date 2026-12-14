// Function: je_render_005a0900
// Address:  0x005a0900 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:35:07.873Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a0900
/*
 * Notes:
 * Return the pointer at +0x44 plus 8, or null. Near-leaf in the D3D9 renderer. No allocation. Keep the virtual slot and the immediate. Sibling functions use the same call with a different constant. A hook must not pop arguments this function leaves for the caller.
 */

struct CInner { char m_pad[8]; int m_n; };
struct CHost { char m_pad[0x44]; CInner* m_p; CInner* Get(); };
CInner* CHost::Get()
{
    if (!m_p)
        return 0;
    return (CInner*)((char*)m_p + 8);
}
