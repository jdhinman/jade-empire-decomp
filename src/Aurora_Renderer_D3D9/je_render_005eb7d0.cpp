// Function: je_render_005eb7d0
// Address:  0x005eb7d0 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:27:26.509Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005eb7d0
/*
 * Notes:
 * Resets a three-field sub-structure and then notifies a helper with a null handle, the classic release-then-clear shape. The zeroing order (counters first, pointer last) means the pointer is still valid if the helper re-enters during the call, but the notification receives null explicitly. The helper is stdcall, so no stack fixup follows the call. Zeroing in this particular order is what pins the source form, and the same function appears twice in the translation unit for two different object types.
 */

extern void __stdcall Helper(void* p);
struct S { void* p; int a; int b; void Clear(); };
void S::Clear() { a = 0; b = 0; p = 0; Helper(0); }
