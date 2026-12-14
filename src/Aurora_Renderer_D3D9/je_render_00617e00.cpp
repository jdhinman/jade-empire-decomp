// Function: je_render_00617e00
// Address:  0x00617e00 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:26:14.359Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00617e00
/*
 * Notes:
 * cdecl wrapper that calls the first argument's method with the other three. Leaf or near-leaf in the D3D9 renderer. It does not allocate. Keep the original stack cleanup and the field offsets; neighboring functions differ by an immediate, a displacement, or which virtual slot they tail-call. A hook that pops the wrong number of arguments will desync the caller. Null is checked only where the original test is present.
 */

struct CObj { void Method(int a, int b, int c); };
void __cdecl Run(CObj* pObj, int nA, int nB, int nC)
{
    pObj->Method(nA, nB, nC);
}
