// Function: je_render_005dc090
// Address:  0x005dc090 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:27:24.795Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dc090
/*
 * Notes:
 * Second member of the same family: it writes the argument pair to +0xc/+0x10, i.e. the same logical fields as its sibling at +0x4/+0x8 but on a different object area. No checks are performed.
 */

struct S { char pad[0xc]; int a; int b; void Set(int x, int y); };
void S::Set(int x, int y) { a = x; b = y; }
