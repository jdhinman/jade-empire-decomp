// Function: je_render_005a1530
// Address:  0x005a1530 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:28:53.961Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a1530
/*
 * Notes:
 * Small extent/volume helper that multiplies three adjacent floats (a cached width/height/depth triple). Because it returns on the FP stack there is no frame and no memory traffic. Callers see zero when any factor is zero, which makes it a cheap 'is degenerate' test as well.
 */

struct S { char pad[0x13c]; float x, y, z; float Vol(); };
float S::Vol() { return z * y * x; }
