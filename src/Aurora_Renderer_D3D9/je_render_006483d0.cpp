// Function: je_render_006483d0
// Address:  0x006483d0 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:27:25.110Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006483d0
/*
 * Notes:
 * Sets four consecutive floats to 1.0f, which is the identity for scale/colour style state. Because no `this` is copied into EAX the routine is a plain member function rather than a constructor. It is the natural counterpart to the zeroing constructor in the same TU.
 */

struct S { float a, b, c, d; void Reset(); };
void S::Reset() { a = 1.0f; b = 1.0f; c = 1.0f; d = 1.0f; }
