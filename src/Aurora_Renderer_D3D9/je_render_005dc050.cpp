// Function: je_render_005dc050
// Address:  0x005dc050 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:27:25.972Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dc050
/*
 * Notes:
 * Sibling of the +0xc/+0x10 setter: it writes the argument pair to +0x4/+0x8. The leading dword at +0x0 is untouched, which usually holds a vtable or type tag. Straight assignment with no validation.
 */

struct S { int pad0; int a; int b; void Set(int x, int y); };
void S::Set(int x, int y) { a = x; b = y; }
