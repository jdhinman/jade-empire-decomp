// Function: je_render_0059eab0
// Address:  0x0059eab0 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:27:24.252Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059eab0
/*
 * Notes:
 * Two-argument setter where only the first parameter matters: it stores it at +0x20 and resets the counter at +0x1c to zero in the same call. The unused second argument is the leftover of a shared setter interface, so callers pass a value and a user-data pointer even though the pointer is dropped here. Resetting the paired field makes this the natural place to hook a 'value changed' event; anything that caches the old value at +0x1c must re-read it after this call.
 */

struct S { char pad[0x1c]; int a; int b; void Set(int x, int y); };
void S::Set(int x, int y) { b = x; a = 0; }
