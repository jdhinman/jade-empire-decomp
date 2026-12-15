// Function: je_render_0059f320
// Address:  0x0059f320 (66 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:03:55.761Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059f320
/*
 * Notes:
 * Role & Subsystem:
 * `CAuroraRenderNode::SetResource` (`Aurora_Renderer_D3D9.cpp`) replaces a reference-counted render resource pointer at `+0x70` on a renderer node, releasing the previously bound resource (and destroying it when its reference count hits zero) before retaining the new resource.
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `__thiscall`): pointer to `CAuroraRenderNode`:
 *   - `+0x70`: `m_pResource` (`CAuroraRenderResource*`), currently attached reference-counted resource.
 * - `CAuroraRenderResource`:
 *   - `+0x5C`: `m_nRefCount` (`int`), intrusive reference count; has non-virtual destructor `~CAuroraRenderResource()`.
 * - `pResource` (`[esp+0x4]`, `CAuroraRenderResource*`): new resource pointer to bind (may be `NULL`, callee-cleaned `ret 0x4`).
 * 
 * Algorithm & Side Effects:
 * If `m_pResource` is non-null, decrements `m_pResource->m_nRefCount`; if the count reaches `0`, invokes `delete m_pResource` (calling `~CAuroraRenderResource()` followed by `operator delete`). Assigns `m_pResource = pResource`, increments `pResource->m_nRefCount` if non-null, and unconditionally returns `true` (`al = 1`).
 * 
 * Edge Cases & Codegen Notes:
 * Does not guard against self-assignment (`pResource == m_pResource` when `m_nRefCount == 1` would delete before re-incrementing). Under MSVC 7.1 `/O2 /G7`, `m_nRefCount--` and `++` emit `add DWORD PTR [...], -1` / `+1`, and `delete` on a non-virtual destructor emits the null-guarded direct destructor call plus `operator delete`, matching all 26 instructions verbatim.
 */

#include "je_common.h"

struct CAuroraRenderResource {
    uint8_t m_pad00[0x5C];
    int m_nRefCount;

    ~CAuroraRenderResource();
};

struct CAuroraRenderNode {
    uint8_t m_pad00[0x70];
    CAuroraRenderResource* m_pResource;

    bool SetResource(CAuroraRenderResource* pResource);
};

bool CAuroraRenderNode::SetResource(CAuroraRenderResource* pResource) {
    if (m_pResource) {
        m_pResource->m_nRefCount--;
        if (m_pResource->m_nRefCount == 0) {
            delete m_pResource;
        }
    }
    m_pResource = pResource;
    if (pResource) {
        pResource->m_nRefCount++;
    }
    return true;
}
