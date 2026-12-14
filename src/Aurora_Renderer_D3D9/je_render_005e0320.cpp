// Function: je_render_005e0320
// Address:  0x005e0320 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:35:01.956Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e0320
/*
 * Notes:
 * Positive this test so the lea is the fall-through. Near-leaf in the D3D9 renderer. No allocation. Keep the virtual slot and the immediate. Sibling functions use the same call with a different constant. A hook must not pop arguments this function leaves for the caller.
 */

struct CNode { char m_pad[4]; int m_n; int* Get(); };
int* CNode::Get()
{
    if (this)
        return &m_n;
    return 0;
}
