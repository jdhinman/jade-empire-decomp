// Function: je_render_006482d0
// Address:  0x006482d0 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:31:14.439Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006482d0
/*
 * Notes:
 * Pointer accessor with a static fallback: when the cached pointer at +0x2a4 is present the function returns it biased by eight bytes, which suggests it points at a header whose payload starts after a two-dword preamble; otherwise it hands back a shared default buffer. Callers can always dereference the result, which is why the fallback exists instead of returning null. Retargeting +0x2a4 selects a different cached block, and patching the bias changes where the payload is assumed to start.
 */

extern char g_default[8];
struct S { char pad[0x2a4]; void* p; char* Get(); };
char* S::Get() { return p ? (char*)p + 8 : g_default; }
