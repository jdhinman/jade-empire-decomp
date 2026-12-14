// Function: je_render_00594240
// Address:  0x00594240 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:28:53.675Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00594240
/*
 * Notes:
 * Flat lookup into a table with three dwords per row, most likely a per-vertex or per-triangle stride. The index is computed as a*3+b with no bounds checking, so callers own the range. Because the base is the object itself, the table is inline in the structure rather than behind a pointer, which means the row count is fixed at compile time. Changing the stride changes the layout contract for every producer of the table, so it is the one constant to keep in sync when repurposing this accessor.
 */

struct S { int data[1]; int Get(int a, int b); };
int S::Get(int a, int b) { return data[a * 3 + b]; }
