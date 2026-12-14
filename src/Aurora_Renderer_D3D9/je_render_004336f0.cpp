// Function: je_render_004336f0
// Address:  0x004336f0 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:28:54.508Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004336f0
/*
 * Notes:
 * Destructor-style helper that releases two owned sub-objects in a fixed order. Saving ESI proves the first call clobbers caller-saved registers, and the tail jump on the second call means the callee returns directly to the outer caller. There are no null checks here, so both releases are unconditional and the sub-object cleanup routines must tolerate being called on whatever they are given; the ordering is meaningful when the second object references the first.
 */

struct A { void A1(); };
struct B { void B1(); };
struct S { char pad[0x8]; A* a; B* b; void f(); };
void S::f() { a->A1(); b->B1(); }
