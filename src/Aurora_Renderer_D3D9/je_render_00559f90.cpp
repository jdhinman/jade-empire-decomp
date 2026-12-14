// Function: je_render_00559f90
// Address:  0x00559f90 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:28:54.843Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00559f90
/*
 * Notes:
 * Cheap 'is this pair wired up' test, typically guarding a device/state pair before use. Both fields must be present; the check short-circuits on the first null. Returning 1 means the object can be used without further validation.
 */

struct S { void* a; void* b; bool Valid(); };
bool S::Valid() { return a && b; }
