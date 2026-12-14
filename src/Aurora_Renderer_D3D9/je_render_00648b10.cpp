// Function: je_render_00648b10
// Address:  0x00648b10 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:27:23.977Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00648b10
/*
 * Notes:
 * Accessor over a dense array of object pointers held at +0x24. The index is not bounds checked, so callers must pass a live slot; out-of-range values read past the array and will crash. It returns the second dword of the pointed-to object, which behaves like a small handle or type id. Because the table pointer is a plain field, swapping the array behind the object reroutes every accessor in this family at once, and that is the cleanest hook for substituting renderer state.
 */

struct T { char pad[0x4]; int v; };
struct S { char pad[0x24]; T** items; int Get(int i); };
int S::Get(int i) { return items[i]->v; }
