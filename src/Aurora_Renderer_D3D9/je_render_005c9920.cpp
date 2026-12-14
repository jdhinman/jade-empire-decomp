// Function: je_render_005c9920
// Address:  0x005c9920 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:41:25.609Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c9920
/*
 * Notes:
 * Subsystem & Role:
 * Reference-counted global render resource setter in Aurora_Renderer_D3D9.cpp. Replaces the active global render resource pointer (`g_pCurrentRenderResource`), releasing the previous resource if non-null and incrementing the reference count on the new resource if non-null.
 * 
 * Parameters & Layout:
 * - `pResource` (`[esp+0x4]`, `CRenderResource*`, `__cdecl`): New render resource pointer to bind (may be `NULL` to clear the active binding).
 * - Global `CRenderResource* g_pCurrentRenderResource`: Currently bound renderer resource pointer.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `g_pCurrentRenderResource`; if non-null, calls `ReleaseRenderResource(g_pCurrentRenderResource)` (`__cdecl`, 4-byte caller cleanup `add esp, 4`).
 * 2. Loads `pResource`, stores it into `g_pCurrentRenderResource`, and tests whether it is non-null.
 * 3. If non-null, tail-calls `AddRefRenderResource(pResource)` via `jmp` after writing the argument back to `[esp+0x4]`.
 * 4. If `pResource == NULL`, returns immediately.
 * 
 * Edge Cases & Codegen Details:
 * - Because release happens before add-ref, passing the same pointer that is already bound with a reference count of 1 would prematurely release it unless the caller holds an extra reference.
 * - MSVC 7.1 (/O2) performs sibling tail-call optimization on the final `AddRefRenderResource` call, reusing the incoming `__cdecl` argument slot `[esp+0x4]` and emitting `jmp` instead of `call` + `add esp, 4` + `ret`.
 */

struct CRenderResource;

extern "C" void AddRefRenderResource(CRenderResource* pResource);
extern "C" void ReleaseRenderResource(CRenderResource* pResource);

extern CRenderResource* g_pCurrentRenderResource;

void SetCurrentRenderResource(CRenderResource* pResource) {
    if (g_pCurrentRenderResource != 0) {
        ReleaseRenderResource(g_pCurrentRenderResource);
    }
    g_pCurrentRenderResource = pResource;
    if (g_pCurrentRenderResource != 0) {
        AddRefRenderResource(g_pCurrentRenderResource);
    }
}
