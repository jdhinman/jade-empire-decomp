// Function: je_render_005f47f0
// Address:  0x005f47f0 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:27:25.676Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f47f0
/*
 * Notes:
 * Convenience wrapper around a shared helper: it supplies the fixed first argument 4 so that callers do not have to remember the mode, and forwards the global as the second. The manual stack cleanup after the call proves the target is cdecl, which matters when relocating or intercepting it. Patching the pushed 4 changes the mode for every caller of this wrapper, and replacing the global changes only the payload.
 */

extern int g_value;
extern void Func(int a, int b);
void Run(void) { Func(4, g_value); }
