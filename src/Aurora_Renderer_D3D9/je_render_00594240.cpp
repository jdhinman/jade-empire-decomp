// Function: je_render_00594240
// Address:  0x00594240 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:28:53.675Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00594240
/*
 * Notes:
 * Flat 3-per-row table lookup, most likely a per-vertex or per-triangle stride of three scalars. The index math is not bounds checked. Any code that depends on the row layout can be retargeted by changing the stride, and the base is the object itself, so this is an ideal hook for remapping a table without touching its producer.
 */

struct S { int data[1]; int Get(int a, int b); };
int S::Get(int a, int b) { return data[a * 3 + b]; }
