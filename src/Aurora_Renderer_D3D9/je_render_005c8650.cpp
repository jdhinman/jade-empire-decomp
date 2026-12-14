// Function: je_render_005c8650
// Address:  0x005c8650 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:36:51.266Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c8650
/*
 * Notes:
 * stdcall function pointer, so the caller does not pop. Near-leaf in the D3D9 renderer. No allocation. The callee pops its own argument on the indirect calls. The compare leaves the result in al. Sibling functions are the same body against a different global.
 */

extern void (__stdcall *g_fnA)(void*);
extern char g_szA[];
void __cdecl Run()
{
    g_fnA(g_szA);
}
