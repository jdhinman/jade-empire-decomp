// Function: je_render_005ca1d0
// Address:  0x005ca1d0 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:27:26.825Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ca1d0
/*
 * Notes:
 * Thin forwarding wrapper around a global singleton: the pointer global is loaded into ECX as `this`, the argument is pushed and the call made. Because the global is dereferenced rather than used as an address, replacing the pointer redirects every caller of this wrapper, which makes it a convenient seam for swapping renderer singletons or intercepting a device command stream. The wrapper performs no validation, so the global must be non-null whenever the function runs.
 */

struct G { void Method(int x); };
extern G* g;
void Run(int x) { g->Method(x); }
