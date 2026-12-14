// Function: je_render_0060b8e0
// Address:  0x0060b8e0 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:36:13.985Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060b8e0
/*
 * Notes:
 * Store 5 at +0x30 and tail-call. Near-leaf in the D3D9 renderer. No allocation. The global or the field offset is the whole behavior. A hook should keep the byte return in al and must not pop a stack argument this function does not take.
 */

struct CMode { char m_pad[0x30]; int m_nMode; void Next(); void Run(); };
void CMode::Run()
{
    m_nMode = 5;
    Next();
}
