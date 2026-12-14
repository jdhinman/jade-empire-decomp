// Function: je_render_005dbe50
// Address:  0x005dbe50 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:27:24.516Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dbe50
/*
 * Notes:
 * Stores a signed/unsigned pair (for example x and y, or min and max) at +0x2c/+0x30 of the renderer object. Pure assignment, no validation, so mods can write out-of-range values freely; the fields are read elsewhere as a couple.
 */

struct S { char pad[0x2c]; int a; int b; void Set(int x, int y); };
void S::Set(int x, int y) { a = x; b = y; }
