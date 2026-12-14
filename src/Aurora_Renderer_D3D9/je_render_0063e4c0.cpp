// Function: je_render_0063e4c0
// Address:  0x0063e4c0 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:27:25.388Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063e4c0
/*
 * Notes:
 * Small policy getter that maps a boolean global to one of two constants. The code is branch free: negating AL sets the carry flag from the non-zero test, sbb turns that into 0 or -1, the mask narrows it to 0x1f and the add biases it to 0x11. The relationship 0x30 - 0x11 = 0x1f is what allows the mask trick, so the two constants cannot be changed independently without losing the shape. Flipping the global at runtime switches the renderer between the two modes.
 */

extern bool g_flag;
int Get(void) { return g_flag ? 0x30 : 0x11; }
