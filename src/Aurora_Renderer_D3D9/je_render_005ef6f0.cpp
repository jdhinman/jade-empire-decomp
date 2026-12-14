// Function: je_render_005ef6f0
// Address:  0x005ef6f0 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:36:00.447Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ef6f0
/*
 * Notes:
 * Near-identical twin of the other clear routine in this TU; the two exist because different object types share the same three-field layout. The pointer is cleared after the two counters, and the helper is notified with null, which is the release-then-clear order that keeps the object consistent if the helper re-enters. Because the helper is stdcall there is no stack fixup after the call, which is the only way to tell this apart from a cdecl variant when patching.
 */

extern void __stdcall Helper(void* p);
struct S { void* p; int a; int b; void Clear(); };
void S::Clear() { a = 0; b = 0; p = 0; Helper(0); }
