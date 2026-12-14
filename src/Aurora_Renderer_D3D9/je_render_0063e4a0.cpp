// Function: je_render_0063e4a0
// Address:  0x0063e4a0 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:28:54.242Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063e4a0
/*
 * Notes:
 * Shutdown/reset hook: the mode global is cleared before the notification so that any code run by the helper observes the cleared state rather than the old one. The single `pop ecx` after the call proves the target is cdecl, which matters when relocating or intercepting it. Patching the pushed immediate changes what the notification carries, and the global can be left set by patching out the store if a subsystem must survive the reset.
 */

extern int g_flag;
extern void __cdecl Notify(int v);
void Reset(void) { g_flag = 0; Notify(0); }
