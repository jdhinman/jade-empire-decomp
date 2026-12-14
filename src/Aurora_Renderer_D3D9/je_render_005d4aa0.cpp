// Function: je_render_005d4aa0
// Address:  0x005d4aa0 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:29:39.265Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d4aa0
/*
 * Notes:
 * Plain polymorphic constructor: the vtable store proves the class has at least one virtual function and no base class with state. The two trailing dwords start at zero. Writing the member clears in reverse declaration order reproduces the exact store order, which is a useful reminder that c2 can reorder independent stores. Patches that add fields should keep +0x4/+0x8 in mind because existing code assumes both are zero after construction.
 */

struct S { virtual void v(); int a; int b; S(); };
void S::v() {}
S::S() { b = 0; a = 0; }
