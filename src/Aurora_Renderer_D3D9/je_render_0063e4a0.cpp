// Function: je_render_0063e4a0
// Address:  0x0063e4a0 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:28:54.242Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063e4a0
/*
 * Notes:
 * Shutdown/reset hook that zeroes a global mode dword and notifies the subsystem with a zero handle. The global is cleared before the call so re-entrant code sees the cleared state. Patching the push immediate changes what the notification carries.
 */

extern int g_flag;
extern void __cdecl Notify(int v);
void Reset(void) { g_flag = 0; Notify(0); }
