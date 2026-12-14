// Function: je_render_00559f90
// Address:  0x00559f90 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:28:54.843Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00559f90
/*
 * Notes:
 * Cheap 'is this pair wired up' test, typically guarding a device and its state object before use. The check short-circuits on the first null, and both failure paths share one return, which is why the listing has a single xor tail. Returning one means the object can be used without further validation, so callers rely on this as the gate; making the predicate stricter here disables the guarded path everywhere at once.
 */

struct S { void* a; void* b; bool Valid(); };
bool S::Valid() { return a && b; }
