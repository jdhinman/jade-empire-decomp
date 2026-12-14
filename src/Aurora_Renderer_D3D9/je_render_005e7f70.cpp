// Function: je_render_005e7f70
// Address:  0x005e7f70 (13 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:38:14.244Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e7f70
/*
 * Notes:
 * Return the float at +0x238 of the argument. Near-leaf in the D3D9 renderer. No allocation. Keep the field offsets and the stack cleanup. Sibling functions differ by a compare constant or a displacement.
 */

struct CObj { char m_pad[0x238]; float m_f; };
float __stdcall Get(CObj* p)
{
    return p->m_f;
}
