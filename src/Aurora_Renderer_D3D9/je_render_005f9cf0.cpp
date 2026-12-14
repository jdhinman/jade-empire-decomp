// Function: je_render_005f9cf0
// Address:  0x005f9cf0 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:29:40.205Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f9cf0
/*
 * Notes:
 * Pass the three floats at +0x44 and the constant 1.0. Near-leaf in the D3D9 renderer. It does not allocate except je_render_00622640, which asks for 12 bytes. Keep the stack cleanup and the field offsets. Neighbor functions use the same body with a different displacement or bit. Null is tested only where the original compare is present.
 */

void __cdecl Use(float a, float b, float c, float d);
struct CHost { char m_pad[0x44]; float m_a, m_b, m_c; void Run(); };
void CHost::Run()
{
    Use(m_a, m_b, m_c, 1.0f);
}
