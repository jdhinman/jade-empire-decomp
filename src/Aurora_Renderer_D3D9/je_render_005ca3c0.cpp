// Function: je_render_005ca3c0
// Address:  0x005ca3c0 (18 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:28:53.406Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ca3c0
/*
 * Notes:
 * Write-through cache guard for a renderer tunable. It avoids dirtying the global when the value is unchanged, which matters because other code may poll the global to detect changes. Mods that need to force a refresh should write the global directly instead of calling this, since an equal value is a no-op.
 */

extern int g_val;
void SetVal(int v) { if (g_val != v) g_val = v; }
