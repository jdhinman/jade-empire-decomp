// Function: je_render_0059d1b0
// Address:  0x0059d1b0 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:28:55.192Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059d1b0
/*
 * Notes:
 * One of a family of capability/state predicates that test a bitfield in the object's first dword. This one requires bits 0 and 12 together, i.e. a base flag plus a mode bit. The members share the same shape and differ only in the mask, so the mask is the entire semantics; clearing either bit disables the predicate.
 */

struct S { unsigned int bits; bool Has(); };
bool S::Has() { return (bits & 0x1001) == 0x1001; }
