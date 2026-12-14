// Function: je_render_0064a5d0
// Address:  0x0064a5d0 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:33:26.960Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064a5d0
/*
 * Notes:
 * Second signed-short accessor over the same pointer table, reading the field two bytes after its sibling at +0x10. Together the two form a pair of 16-bit values packed after the object header, most likely a size or a pair of counts. The signed widening means callers can legitimately see negative values, so clamping code that assumes non-negative input would be wrong here.
 */

struct T { char pad[0x12]; short s; };
struct S { char pad[0x24]; T** items; int Get(int i); };
int S::Get(int i) { return items[i]->s; }
