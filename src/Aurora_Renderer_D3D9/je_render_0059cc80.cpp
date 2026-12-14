// Function: je_render_0059cc80
// Address:  0x0059cc80 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:39:51.722Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059cc80
/*
 * Notes:
 * RegisterRenderResource configures a Direct3D 9 renderer resource object and appends it to the global render-resource tracking list in Aurora_Renderer_D3D9.cpp.
 * 
 * Parameters & Globals:
 * - `pResource` (`[esp+0x4]`): Pointer to a `CRenderResource` instance to configure and register.
 * - `nParam` (`[esp+0x8]`): 32-bit configuration parameter forwarded to `CRenderResource::Configure` (`0x0059C870`).
 * - `g_RenderResourceList` (`0x0076ECAC`): Global container instance whose `__thiscall` insertion method `AddEntry` (`0x005B1BD0`) takes a `void* const&` entry reference.
 * - Return value (`EAX`): Returns `1` on success, or `0` if `pResource` is null.
 * 
 * Behavior & Side Effects:
 * - Guards against null `pResource` with an early `return 0`.
 * - Captures `void* pEntry = pResource`, calls `pResource->Configure(nParam)` (`__thiscall`, `ret 0x4`), then invokes `g_RenderResourceList.AddEntry(pEntry)` (`__thiscall`, `ret 0x4`) passing `&pEntry`.
 * - Returns `1` unconditionally once registered.
 * 
 * Codegen Notes:
 * - Binding `void* pEntry = pResource` before calling `Configure(nParam)` makes `pResource` dead across the call so no callee-saved register is needed, and causes MSVC 7.1 to coalesce `pEntry` into the `pResource` parameter stack slot via `mov DWORD PTR [esp+0x8], ecx` before taking `lea ecx, [esp+0x4]` for `AddEntry`.
 */

#include "je_common.h"

class CRenderResource {
public:
    void Configure(int nParam);
};

class CRenderResourceList {
public:
    void AddEntry(void* const& rpResource);
};

extern CRenderResourceList g_RenderResourceList;

int RegisterRenderResource(CRenderResource* pResource, int nParam) {
    if (pResource == 0) {
        return 0;
    }
    void* pEntry = pResource;
    pResource->Configure(nParam);
    g_RenderResourceList.AddEntry(pEntry);
    return 1;
}
