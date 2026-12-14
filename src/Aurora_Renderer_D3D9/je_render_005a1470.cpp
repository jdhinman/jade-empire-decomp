// Function: je_render_005a1470
// Address:  0x005a1470 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:26:08.526Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a1470
/*
 * Notes:
 * Copy two global floats through the two pointers. Leaf or near-leaf in the D3D9 renderer. It does not allocate. Keep the original stack cleanup and the field offsets; neighboring functions differ by an immediate, a displacement, or which virtual slot they tail-call. A hook that pops the wrong number of arguments will desync the caller. Null is checked only where the original test is present.
 */

extern float g_fA;
extern float g_fB;
void __cdecl Load(float* pA, float* pB)
{
    *pA = g_fA;
    *pB = g_fB;
}
