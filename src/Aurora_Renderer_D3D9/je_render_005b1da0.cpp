// Function: je_render_005b1da0
// Address:  0x005b1da0 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:39:14.415Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b1da0
/*
 * Notes:
 * Store a vtable and tail-call the object at +4. Near-leaf in the D3D9 renderer. No allocation. Keep the offset and, where it tail-calls, the this adjustment. A hook must leave ecx as the callee expects it.
 */

extern int g_vt;
struct CInner { void Init(); };
struct CHost { int* m_pVt; CInner m_inner; void Init(); };
void CHost::Init()
{
    m_pVt = &g_vt;
    m_inner.Init();
}
