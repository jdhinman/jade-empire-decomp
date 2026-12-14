// Function: je_render_005ef1d0
// Address:  0x005ef1d0 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:35:03.109Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ef1d0
/*
 * Notes:
 * Return 1 when the global dword equals 1. Near-leaf in the D3D9 renderer. No allocation. Keep the virtual slot and the immediate. Sibling functions use the same call with a different constant. A hook must not pop arguments this function leaves for the caller.
 */

extern int g_nMode;
unsigned char __cdecl Active()
{
    return g_nMode == 1;
}
