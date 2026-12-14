// Function: je_render_005ca1d0
// Address:  0x005ca1d0 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:27:26.825Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ca1d0
/*
 * Notes:
 * Thin forwarding wrapper around a global singleton: the pointer global is loaded, the int argument pushed, and the call made with the singleton in ECX. Replacing the global pointer redirects the call, which makes this a convenient hook for swapping renderer singletons.
 */

struct G { void Method(int x); };
extern G* g;
void Run(int x) { g->Method(x); }
