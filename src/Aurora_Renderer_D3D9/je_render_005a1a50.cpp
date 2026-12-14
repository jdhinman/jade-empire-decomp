// Function: je_render_005a1a50
// Address:  0x005a1a50 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:39:12.112Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a1a50
/*
 * Notes:
 * If the pointer at 0 is set, pass it to a cdecl helper. Near-leaf in the D3D9 renderer. No allocation. Keep the offset and, where it tail-calls, the this adjustment. A hook must leave ecx as the callee expects it.
 */

void __cdecl Use(void* p);
struct CHost { void* m_p; void Run(); };
void CHost::Run()
{
    if (m_p)
        Use(m_p);
}
