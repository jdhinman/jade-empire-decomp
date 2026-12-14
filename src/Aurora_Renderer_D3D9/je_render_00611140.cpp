// Function: je_render_00611140
// Address:  0x00611140 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:35:04.276Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00611140
/*
 * Notes:
 * Store zero to a global. Near-leaf in the D3D9 renderer. No allocation. Keep the virtual slot and the immediate. Sibling functions use the same call with a different constant. A hook must not pop arguments this function leaves for the caller.
 */

extern int g_nFlag;
void __cdecl Clear()
{
    g_nFlag = 0;
}
