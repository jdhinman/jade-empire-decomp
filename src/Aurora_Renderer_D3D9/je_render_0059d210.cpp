// Function: je_render_0059d210
// Address:  0x0059d210 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:28:56.192Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059d210
/*
 * Notes:
 * Fourth predicate of the family, requiring bits 0, 13 and 15. The masks walk single bits upward, which is typical of enumerated capability sets, so the bit number is effectively the feature id.
 */

struct S { unsigned int bits; bool Has(); };
bool S::Has() { return (bits & 0xa001) == 0xa001; }
