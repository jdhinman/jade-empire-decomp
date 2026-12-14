// Function: je_render_006483d0
// Address:  0x006483d0 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:27:25.110Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006483d0
/*
 * Notes:
 * Initialises four consecutive floats to 1.0f, the multiplicative identity, which is the standard way to reset scale or colour weights. No `this` copy into EAX appears, so this is an ordinary member function rather than a constructor; it is meant to be called repeatedly on a live object. Because all four stores use one register loaded with the bit pattern 0x3f800000, changing the reset value means changing a single immediate. It is the natural counterpart to the zeroing constructor in the same translation unit.
 */

struct S { float a, b, c, d; void Reset(); };
void S::Reset() { a = 1.0f; b = 1.0f; c = 1.0f; d = 1.0f; }
