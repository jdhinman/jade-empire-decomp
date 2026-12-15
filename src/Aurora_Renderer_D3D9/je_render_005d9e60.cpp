// Function: je_render_005d9e60
// Address:  0x005d9e60 (129 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:25:29.273Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d9e60
/*
 * Notes:
 * Subsystem & Role:
 * `CAurRenderResource::UnregisterAndRelease()` (VA `0x005d9e60`, 129 bytes, `Aurora_Renderer_D3D9.cpp`) removes a D3D9 render resource object from the global tracked render-resource list, keeps all subsequent entries' cached list indices consistent, and frees its owned heap data buffer.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`, `CAurRenderResource*`):
 *   - `+0x00`: `int m_nListIndex` — cached 0-based index of this resource within `g_aRenderResources`, or negative (`< 0`, typically `-1`) if not registered.
 *   - `+0x20`: `unsigned char* m_pData` — heap-allocated buffer freed via `operator delete` (`0x006b2306`) and cleared to `NULL`.
 * - Global `g_aRenderResources` (`0x0079be50`, `CAurRenderResourceList` / `CExoArrayList<CAurRenderResource*>`):
 *   - `+0x00` (`0x0079be50`): `CAurRenderResource** m_pElements`
 *   - `+0x04` (`0x0079be54`): `int m_nCount`
 *   - `+0x08` (`0x0079be58`): `int m_nAllocated`
 * 
 * Algorithm & Edge Cases:
 * 1. If `m_nListIndex >= 0`:
 *    - Iterates `i` from `m_nListIndex + 1` to `g_aRenderResources.m_nCount - 1`, decrementing each subsequent resource's `m_nListIndex` by 1 so their cached positions remain valid after removal.
 *    - Calls `g_aRenderResources.DelIndex(m_nListIndex)`, which decrements `m_nCount` and shifts `m_pElements[i + 1]` left into `m_pElements[i]` for `i = m_nListIndex .. m_nCount - 1`.
 *    - Note that `this->m_nListIndex` itself is not reset to `-1` here; callers (`0x005da020`, `0x00648910`) are destructors/cleanup paths.
 * 2. If `m_pData != NULL`, frees it with `delete[] m_pData` (`0x006b2306`), then unconditionally clears `m_pData = NULL`.
 * 
 * Compiler Codegen Notes (MSVC 7.1 /O2 /G7):
 * - Inlining `CAurRenderResourceList::DelIndex(m_nListIndex)` evaluates `m_nListIndex` into `eax` before decrementing `m_nCount` (`sub ecx, 1; cmp eax, ecx; mov [g_aRenderResources.m_nCount], ecx`), matching all 40 instructions including `/G7` `add eax, 1`, `add DWORD PTR [ecx], -1`, and loop-alignment NOPs (`lea esp, [esp+0]`, `lea ebx, [ebx+0]`).
 */

#include "je_common.h"

class CAurRenderResource {
public:
    int m_nListIndex;
    unsigned char m_pad04[0x1c];
    unsigned char* m_pData;

    void UnregisterAndRelease();
};

struct CAurRenderResourceList {
    CAurRenderResource** m_pElements;
    int m_nCount;
    int m_nAllocated;

    void DelIndex(int nIndex) {
        m_nCount--;
        for (int i = nIndex; i < m_nCount; ++i) {
            m_pElements[i] = m_pElements[i + 1];
        }
    }
};

extern CAurRenderResourceList g_aRenderResources;

void CAurRenderResource::UnregisterAndRelease() {
    if (m_nListIndex >= 0) {
        for (int i = m_nListIndex + 1; i < g_aRenderResources.m_nCount; ++i) {
            g_aRenderResources.m_pElements[i]->m_nListIndex--;
        }
        g_aRenderResources.DelIndex(m_nListIndex);
    }
    if (m_pData != 0) {
        delete[] m_pData;
    }
    m_pData = 0;
}
