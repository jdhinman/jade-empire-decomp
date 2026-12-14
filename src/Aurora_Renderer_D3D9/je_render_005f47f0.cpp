// Function: je_render_005f47f0
// Address:  0x005f47f0 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:27:25.676Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f47f0
/*
 * Notes:
 * Plain cdecl call site: argument one is the constant 4 and argument two is the dword global. It is a convenience wrapper so callers do not have to remember the constant mode value; patching the pushed 4 changes the mode passed to the shared helper.
 */

extern int g_value;
extern void Func(int a, int b);
void Run(void) { Func(4, g_value); }
