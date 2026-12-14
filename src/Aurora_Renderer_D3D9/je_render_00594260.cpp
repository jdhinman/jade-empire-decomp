// Function: je_render_00594260
// Address:  0x00594260 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:25:56.447Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00594260
/*
 * Notes:
 * Table lookup at index a*3+b. Leaf or near-leaf in the D3D9 renderer. It does not allocate. Keep the original stack cleanup and the field offsets; neighboring functions differ by an immediate, a displacement, or which virtual slot they tail-call. A hook that pops the wrong number of arguments will desync the caller. Null is checked only where the original test is present.
 */

extern int g_table[];
int __stdcall At(int nA, int nB)
{
    return g_table[nA * 3 + nB];
}
