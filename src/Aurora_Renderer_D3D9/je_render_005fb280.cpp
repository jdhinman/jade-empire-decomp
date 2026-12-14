// Function: je_render_005fb280
// Address:  0x005fb280 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:36:58.108Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005fb280
/*
 * Notes:
 * Return the nonzero test as an int so eax is cleared before the compare. Near-leaf in the D3D9 renderer. No allocation. The callee pops its own argument on the indirect calls. The compare leaves the result in al. Sibling functions are the same body against a different global.
 */

extern int g_nB;
int __cdecl Set()
{
    return g_nB != 0;
}
