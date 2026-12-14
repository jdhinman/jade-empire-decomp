// Function: je_render_005dc090
// Address:  0x005dc090 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:27:24.795Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dc090
/*
 * Notes:
 * Third member of the same setter family: identical code to its siblings but targeting +0xc/+0x10, the fields immediately before the +0x2c pair. The family exists because one object exposes several independent couples rather than an array, so each partner has its own named accessor. All of them are pure stores with no side effects, which makes them trivially patchable: redirecting one member changes exactly one field and nothing else.
 */

struct S { char pad[0xc]; int a; int b; void Set(int x, int y); };
void S::Set(int x, int y) { a = x; b = y; }
