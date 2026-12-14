// Function: je_render_005a1530
// Address:  0x005a1530 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:28:53.961Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a1530
/*
 * Notes:
 * Extent or volume helper that multiplies a cached width/height/depth triple. It returns straight on the x87 stack with no frame and no memory writes, so it is cheap enough for per-frame use and trivially safe to call. A zero in any factor yields zero, which lets callers use it as a degenerate-size test as well. The reverse multiplication order relative to the field order is a reminder that the source wrote the operands z-first; changing the order would still compute the same value but would not match.
 */

struct S { char pad[0x13c]; float x, y, z; float Vol(); };
float S::Vol() { return z * y * x; }
