// Function: je_render_004336f0
// Address:  0x004336f0 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:28:54.508Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004336f0
/*
 * Notes:
 * Destructor-style helper that releases two owned sub-objects. The second release is a tail jump, so the callee returns straight to the outer caller; the saved ESI proves the first call clobbers it. Null checks live in the callees, so this runs both releases unconditionally.
 */

struct A { void A1(); };
struct B { void B1(); };
struct S { char pad[0x8]; A* a; B* b; void f(); };
void S::f() { a->A1(); b->B1(); }
