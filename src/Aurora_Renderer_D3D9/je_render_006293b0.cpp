// Function: je_render_006293b0
// Address:  0x006293b0 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:27:23.698Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006293b0
/*
 * Notes:
 * Default constructor of a small Aurora renderer helper. It stores zero into the four leading dwords, so the object starts with all four fields cleared; there is no vtable store, meaning the class has no virtuals and no other initialisation. Modders can rely on these four fields being zero right after construction.
 */

struct S { int a, b, c, d; S(); };
S::S() { a = 0; b = 0; c = 0; d = 0; }
