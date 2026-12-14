// Function: je_render_0059df90
// Address:  0x0059df90 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:39:10.934Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059df90
/*
 * Notes:
 * Store 1 at +0x124 of the object at +0x38. Near-leaf in the D3D9 renderer. No allocation. Keep the offset and, where it tail-calls, the this adjustment. A hook must leave ecx as the callee expects it.
 */

struct CInner { char m_pad[0x124]; int m_n; };
struct CHost { char m_pad[0x38]; CInner* m_p; void Arm(); };
void CHost::Arm()
{
    m_p->m_n = 1;
}
