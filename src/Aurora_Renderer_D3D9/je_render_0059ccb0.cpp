// Function: je_render_0059ccb0
// Address:  0x0059ccb0 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:40:05.312Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059ccb0
/*
 * Notes:
 * Role & Subsystem:
 * Render resource initialization and registration helper in Aurora_Renderer_D3D9.cpp (VA 0x0059CCB0, 46 bytes; called from VA 0x005F4660). Initializes a renderer resource object from an opaque handle and registers it in the global renderer resource tracking list.
 * 
 * Parameters & State:
 * Uses the `__cdecl` calling convention with two parameters: `void* pRawResource` (`[esp+0x4]`) and `int nParam` (`[esp+0x8]`). Returns `int` (`1` on success, `0` if `pRawResource` is null). Accesses the global `CRenderResourceList g_renderResourceList` instance at VA `0x0076ECAC`.
 * 
 * Algorithm & Side Effects:
 * Guards against a null `pRawResource` pointer, returning `0` immediately when null. Otherwise, casts `pRawResource` to `CRenderResource*`, invokes `pResource->Initialize(nParam)` (VA `0x0059C070`), and registers the pointer in `g_renderResourceList` via `AddUnique(pResource)` (VA `0x005B1BD0`, which scans the `CExoArrayList` for duplicates before appending). Returns `1`.
 * 
 * Edge Cases & Invariants:
 * Null resource pointers are safely rejected without modifying `g_renderResourceList`. Duplicate registrations are prevented inside `AddUnique`.
 * 
 * Compiler Codegen:
 * MSVC .NET 2003 (`/O2 /Oy`) casts `pRawResource` into a local `CRenderResource*` after the null check so its address can be passed by `const&` to `AddUnique`. Because `pRawResource` is dead after the cast, the compiler reuses its parameter slot (`[esp+0x8]` after `push eax`) and emits `mov DWORD PTR [esp+0x8], ecx` prior to `Initialize` (`stack_delta = 0`).
 */

#include "je_common.h"

class CRenderResource {
public:
    void Initialize(int nParam);
};

class CRenderResourceList {
public:
    void AddUnique(CRenderResource* const& pResource);
};

extern CRenderResourceList g_renderResourceList;

int __cdecl RegisterRenderResource(void* pRawResource, int nParam)
{
    if (pRawResource == 0)
    {
        return 0;
    }

    CRenderResource* pResource = static_cast<CRenderResource*>(pRawResource);
    pResource->Initialize(nParam);
    g_renderResourceList.AddUnique(pResource);
    return 1;
}
