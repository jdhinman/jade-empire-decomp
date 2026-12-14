// Function: je_render_0059d1d0
// Address:  0x0059d1d0 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:28:55.542Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059d1d0
/*
 * Notes:
 * Sibling predicate of the 0x1001 test, requiring bits 0 and 13. It distinguishes a second mode from the family's base state. Because the test is an all-bits-present compare, clearing either bit disables it.
 */

struct S { unsigned int bits; bool Has(); };
bool S::Has() { return (bits & 0x2001) == 0x2001; }
