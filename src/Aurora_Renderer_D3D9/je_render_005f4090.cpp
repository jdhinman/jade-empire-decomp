// Function: je_render_005f4090
// Address:  0x005f4090 (64 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:51:38.862Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f4090
/*
 * Notes:
 * AcquireRenderResource (0x005f4090, Aurora_Renderer_D3D9.cpp) is a 64-byte __cdecl renderer resource loader that acquires a named D3D9 render resource (such as a texture/material) or falls back to an AddRef'd default placeholder resource when the name is missing or sentinel "NULL".
 * 
 * Parameters & Calling Convention:
 * - Takes one `__cdecl` argument `const char* szName` at `[esp+0x4]`; returns `CAurRenderResource*` in EAX.
 * 
 * Algorithm & Side Effects:
 * - Validates that `szName` is non-null, non-empty (`szName[0] != '\0'`), and not equal to the literal string `"NULL"` (0x006e173c).
 * - If valid, tail-calls `LoadNamedRenderResource(szName)` (0x0059cd00) to locate or load the requested resource.
 * - Otherwise, retrieves the singleton default resource via `GetDefaultRenderResource()` (0x0059cb30), increments its reference count at offset `+0x4` via `AddRefRenderResource(pDefault)` (0x00599680), and returns `pDefault`.
 * 
 * Codegen Notes:
 * - Under `/O2 /Oi`, `strcmp("NULL", szName) == 0` compiles to an inline 5-byte `repz cmpsb` comparing `ds:[esi]` (`"NULL"`) against `es:[edi]` (`szName`) with `ecx = 5`.
 * - The valid path restores `esi`, stores `szName` back into `[esp+0x4]`, and dispatches `LoadNamedRenderResource` as a sibling tail jump (`jmp`), keeping `stack_delta == 0`.
 */

#include "je_common.h"
#include <string.h>

struct CAurRenderResource;

extern CAurRenderResource* LoadNamedRenderResource(const char* szName);
extern CAurRenderResource* GetDefaultRenderResource();
extern void AddRefRenderResource(CAurRenderResource* pResource);

CAurRenderResource* AcquireRenderResource(const char* szName)
{
    if (szName != 0 && szName[0] != '\0' && strcmp("NULL", szName) != 0) {
        return LoadNamedRenderResource(szName);
    }
    CAurRenderResource* pDefault = GetDefaultRenderResource();
    AddRefRenderResource(pDefault);
    return pDefault;
}
