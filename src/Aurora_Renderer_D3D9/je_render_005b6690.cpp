// Function: je_render_005b6690
// Address:  0x005b6690 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:26:04.314Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b6690
/*
 * Notes:
 * Forward both arguments around a global name. Leaf or near-leaf in the D3D9 renderer. It does not allocate. Keep the original stack cleanup and the field offsets; neighboring functions differ by an immediate, a displacement, or which virtual slot they tail-call. A hook that pops the wrong number of arguments will desync the caller. Null is checked only where the original test is present.
 */

extern char g_szName[];
void __cdecl Use(int nA, char* pName, int nB);
void __cdecl Run(int nA, int nB)
{
    Use(nA, g_szName, nB);
}
