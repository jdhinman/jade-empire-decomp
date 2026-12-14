// Function: je_render_0059d230
// Address:  0x0059d230 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:28:56.502Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059d230
/*
 * Notes:
 * Fifth predicate, requiring bit 0 plus bits 13 and 17. Being the widest mask in the group it is the most restrictive state, which fits a 'fully initialised' test used before the heavier rendering paths.
 */

struct S { unsigned int bits; bool Has(); };
bool S::Has() { return (bits & 0x22001) == 0x22001; }
