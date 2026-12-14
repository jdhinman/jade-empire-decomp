// Function: je_render_006293b0
// Address:  0x006293b0 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:27:23.698Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006293b0
/*
 * Notes:
 * Default constructor of a small Aurora renderer helper. All four leading dwords are cleared and the object address is returned in EAX, which is the signature MSVC emits for a constructor whose value may be used in an expression. No vtable store appears, so the class is non-polymorphic and has no base class with state; everything the object needs at construction time is these four zero dwords. Mods that add fields should place them after +0x10 to avoid disturbing callers that assume the first four dwords are zero, and hooking this constructor is the cheapest way to observe every instance the renderer creates.
 */

struct S { int a, b, c, d; S(); };
S::S() { a = 0; b = 0; c = 0; d = 0; }
