// Function: je_render_005d6b00
// Address:  0x005d6b00 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:39:15.612Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d6b00
/*
 * Notes:
 * Tail-call the object embedded at +0x70 of the global. Near-leaf in the D3D9 renderer. No allocation. Keep the offset and, where it tail-calls, the this adjustment. A hook must leave ecx as the callee expects it.
 */

struct CInner { void Run(); };
struct CObj { char m_pad[0x70]; CInner m_inner; };
extern CObj* g_pObj;
void __cdecl Go()
{
    g_pObj->m_inner.Run();
}
