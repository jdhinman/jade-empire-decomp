// Function: je_render_005c8f90
// Address:  0x005c8f90 (13 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:38:10.770Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c8f90
/*
 * Notes:
 * Return the global table entry selected by the global index. Near-leaf in the D3D9 renderer. No allocation. Keep the field offsets and the stack cleanup. Sibling functions differ by a compare constant or a displacement.
 */

extern int g_nIndex;
extern int g_table[];
int __cdecl At()
{
    return g_table[g_nIndex];
}
