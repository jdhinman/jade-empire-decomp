// Function: je_render_0063e4c0
// Address:  0x0063e4c0 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:27:25.388Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063e4c0
/*
 * Notes:
 * Small policy getter that maps a boolean global to one of two constants (0x30 and 0x11) using the mask trick c2 emits for two values differing by 0x1f. Flipping the global at runtime switches the renderer between the two modes; patching the two immediates changes the returned codes.
 */

extern bool g_flag;
int Get(void) { return g_flag ? 0x30 : 0x11; }
