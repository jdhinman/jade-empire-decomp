// Function: je_render_0059d1f0
// Address:  0x0059d1f0 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:28:55.863Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059d1f0
/*
 * Notes:
 * Third member of the predicate family; it requires bits 0, 13 and 14 at once, i.e. a combination state rather than a single flag. Useful for feature gating where two mode bits must agree.
 */

struct S { unsigned int bits; bool Has(); };
bool S::Has() { return (bits & 0x6001) == 0x6001; }
