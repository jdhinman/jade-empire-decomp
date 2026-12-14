// Function: je_render_005dc050
// Address:  0x005dc050 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:27:25.972Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dc050
/*
 * Notes:
 * Sibling of the +0xc/+0x10 setter: same body, but the pair lands at +0x4/+0x8, immediately after the object's first dword. That leading dword is left untouched, which usually means it is a vtable or type tag the setter must not disturb. Straight assignment with no validation, so range checking belongs to the consumer. Because the two couples are adjacent, a mod that repurposes the object should keep straight which accessor writes which pair.
 */

struct S { int pad0; int a; int b; void Set(int x, int y); };
void S::Set(int x, int y) { a = x; b = y; }
