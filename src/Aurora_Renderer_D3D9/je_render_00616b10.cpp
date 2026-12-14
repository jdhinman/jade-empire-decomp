// Function: je_render_00616b10
// Address:  0x00616b10 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:26:02.508Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00616b10
/*
 * Notes:
 * If the object argument has a pointer at +0x6C, tail-call with that pointer. Leaf or near-leaf in the D3D9 renderer. It does not allocate. Keep the original stack cleanup and the field offsets; neighboring functions differ by an immediate, a displacement, or which virtual slot they tail-call. A hook that pops the wrong number of arguments will desync the caller. Null is checked only where the original test is present.
 */

struct CObj { char m_pad[0x6c]; void* m_pInner; };
void __stdcall Forward(void* p);
void __stdcall Run(CObj* pObj)
{
    if (pObj->m_pInner)
        Forward(pObj->m_pInner);
}
