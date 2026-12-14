// Function: je_render_005dbe50
// Address:  0x005dbe50 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:27:24.516Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dbe50
/*
 * Notes:
 * Plain pair assignment for a coordinate-like couple stored at +0x2c/+0x30 in the renderer object. There is no validation, clamping or dirty-flag update, so the values are taken verbatim; any range checking lives in the caller or in the code that later consumes the pair. Because both stores happen in order with no intervening read, the object is briefly inconsistent for the duration of one instruction, which only matters to concurrent readers; single-threaded renderer code can ignore it.
 */

struct S { char pad[0x2c]; int a; int b; void Set(int x, int y); };
void S::Set(int x, int y) { a = x; b = y; }
