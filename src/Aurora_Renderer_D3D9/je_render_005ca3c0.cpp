// Function: je_render_005ca3c0
// Address:  0x005ca3c0 (18 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:28:53.406Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ca3c0
/*
 * Notes:
 * Write-through cache guard for a renderer tunable stored in a plain global. The comparison means an unchanged value does not dirty memory, which matters when other code polls the global to notice changes, and it also keeps the store out of the cache line when nothing meaningful happened. Anything that must force a refresh has to write the global directly instead of calling this, since passing the current value is a no-op. The function is the ideal hook for observing tunable changes as they happen.
 */

extern int g_val;
void SetVal(int v) { if (g_val != v) g_val = v; }
