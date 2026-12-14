// Function: je_render_005c98c0
// Address:  0x005c98c0 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:41:17.096Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c98c0
/*
 * Notes:
 * Updates a global reference-counted D3D9 renderer resource pointer (`g_pCurrentRenderResource` at `0x0076F76C`) with proper reference-count lifecycle management. Sibling setters at `0x005C98F0` (`0x0076F770`) and `0x005C9920` (`0x0076F778`) manage adjacent global renderer resource slots in the same pattern, and renderer state management at `0x005E70A0` calls this routine.
 * 
 * Parameters and helpers:
 * - `CRenderResource* pResource` (`[esp+0x4]`): new resource pointer to bind, or `NULL` to clear the slot.
 * - `ReleaseRenderResourceRef` (`0x00599690`, `__cdecl`): decrements the resource's intrusive refcount at `+0x04` and invokes its virtual deleting destructor (`vtable[0](1)`) when the count reaches zero.
 * - `AddRenderResourceRef` (`0x00599680`, `__cdecl`): increments the intrusive refcount at `+0x04`.
 * 
 * Algorithm and edge cases:
 * 1. If `g_pCurrentRenderResource` is currently non-null, calls `ReleaseRenderResourceRef` on the old pointer.
 * 2. Stores `pResource` into `g_pCurrentRenderResource`.
 * 3. If `pResource` is non-null, tail-calls `AddRenderResourceRef(pResource)`.
 * 4. Note the release-before-addref ordering: passing the exact same pointer already stored in `g_pCurrentRenderResource` when its refcount is `1` would destroy it before incrementing, so callers must either hold an external reference or avoid redundant self-assignment with refcount `1`.
 * 
 * Compiler codegen notes:
 * - MSVC .NET 2003 (`/O2`) interleaves `test eax, eax` with `mov ds:[0x76F76C], eax` (which preserves flags) and performs sibling tail-call optimization (`mov DWORD PTR [esp+0x4], eax; jmp 0x599680`) for the final `AddRenderResourceRef` call.
 */

#include "je_common.h"

struct CRenderResource;

extern void AddRenderResourceRef(CRenderResource* pResource);
extern void ReleaseRenderResourceRef(CRenderResource* pResource);

extern CRenderResource* g_pCurrentRenderResource;

void SetCurrentRenderResource(CRenderResource* pResource) {
    if (g_pCurrentRenderResource != 0) {
        ReleaseRenderResourceRef(g_pCurrentRenderResource);
    }
    g_pCurrentRenderResource = pResource;
    if (pResource != 0) {
        AddRenderResourceRef(pResource);
    }
}
