// Function: je_render_005a2650
// Address:  0x005a2650 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:39:13.260Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a2650
/*
 * Notes:
 * Zero the ints at +4, +8, and +0xC and return this. Near-leaf in the D3D9 renderer. No allocation. Keep the offset and, where it tail-calls, the this adjustment. A hook must leave ecx as the callee expects it.
 */

struct CThree { char m_pad[4]; int m_a, m_b, m_c; CThree* Clear(); };
CThree* CThree::Clear()
{
    m_a = 0;
    m_b = 0;
    m_c = 0;
    return this;
}
