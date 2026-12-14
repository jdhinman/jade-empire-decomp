// Function: je_render_0059eab0
// Address:  0x0059eab0 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:27:24.252Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059eab0
/*
 * Notes:
 * Two-argument setter where only the first parameter is used: it stores it at +0x20 and resets the counter/flag at +0x1c to zero. The unused second parameter suggests a common interface shape (set value plus user data). Hooking here resets the paired state whenever the value is assigned.
 */

struct S { char pad[0x1c]; int a; int b; void Set(int x, int y); };
void S::Set(int x, int y) { b = x; a = 0; }
