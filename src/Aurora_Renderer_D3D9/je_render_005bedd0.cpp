// Function: je_render_005bedd0
// Address:  0x005bedd0 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:26:12.136Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005bedd0
/*
 * Notes:
 * Same call, with the argument named so it is loaded before the global. Leaf or near-leaf in the D3D9 renderer. It does not allocate. Keep the original stack cleanup and the field offsets; neighboring functions differ by an immediate, a displacement, or which virtual slot they tail-call. A hook that pops the wrong number of arguments will desync the caller. Null is checked only where the original test is present.
 */

extern int g_nGen;
void __cdecl Use(int nA, int nZero, int nGen);
void __cdecl Run(int n)
{
    int nArg = n;
    Use(nArg, 0, g_nGen - 1);
}
