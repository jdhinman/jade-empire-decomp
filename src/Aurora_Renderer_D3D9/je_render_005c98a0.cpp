// Function: je_render_005c98a0
// Address:  0x005c98a0 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:31:13.557Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c98a0
/*
 * Notes:
 * Tiny quantiser used by the renderer to turn a numeric level into one of two mode codes: anything below 3 becomes 2 and anything from 3 up becomes 4. The setge/lea pair is c2's branch-free select, so the function always writes the global exactly once. Changing the comparison constant moves the threshold, and changing the lea constant changes the spacing of the resulting codes. The write is unconditional, which means polling code can rely on the global being refreshed on every call.
 */

extern int g_mode;
void SetMode(int n) { g_mode = (n >= 3) ? 4 : 2; }
