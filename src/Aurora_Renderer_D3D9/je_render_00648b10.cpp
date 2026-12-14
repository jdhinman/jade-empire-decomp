// Function: je_render_00648b10
// Address:  0x00648b10 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:27:23.977Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00648b10
/*
 * Notes:
 * Accessor over an array of object pointers stored at +0x24. The index is not bounds checked, so callers must pass a valid slot. It returns the second dword of the pointed-to object, which behaves like a small handle/ID field. Useful hook point for renderer state lookups.
 */

struct T { char pad[0x4]; int v; };
struct S { char pad[0x24]; T** items; int Get(int i); };
int S::Get(int i) { return items[i]->v; }
