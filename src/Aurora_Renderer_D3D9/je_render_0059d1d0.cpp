// Function: je_render_0059d1d0
// Address:  0x0059d1d0 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:28:55.542Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059d1d0
/*
 * Notes:
 * Sibling predicate of the 0x1001 test in the same family of bitfield checks. It requires bits 0 and 13 together, which distinguishes a second mode from the family's base state. The test is an all-bits-present compare rather than an any-bit test, so clearing either bit disables it; nothing is cached and nothing is written, which makes it safe to call per frame. The two immediates carry the whole meaning, so patching them consistently retargets which combination the renderer treats as enabled.
 */

struct S { unsigned int bits; bool Has(); };
bool S::Has() { return (bits & 0x2001) == 0x2001; }
