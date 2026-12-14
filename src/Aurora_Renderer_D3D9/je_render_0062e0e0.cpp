// Function: je_render_0062e0e0
// Address:  0x0062e0e0 (52 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:25:45.437Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062e0e0
/*
 * Notes:
 * Subsystem & Role: Aurora renderer dynamic array copy helper (`CopyAuroraArrayList`, in `Aurora_Renderer_D3D9.cpp`, called by `0x0062e120`). Deep-copies a 4-byte-element `CAuroraArrayList` (such as a `CExoArrayList<uint32_t>` or pointer list) from a source container into a destination container.
 * 
 * Parameters & Layout:
 * - `pDst` (`[esp+0x04]`, `__cdecl`): Destination `CAuroraArrayList*` receiving the copied elements.
 * - `pSrc` (`[esp+0x08]`, `__cdecl`): Source `const CAuroraArrayList*` to copy from.
 * - Container layout (`CAuroraArrayList`):
 *   - `+0x00`: `uint32_t* m_pElements` (heap-allocated 4-byte element array)
 *   - `+0x04`: `int32_t m_nCount` (current element count)
 *   - `+0x08`: `int32_t m_nArraySize` (allocated capacity)
 * 
 * Algorithm & Side Effects:
 * 1. Caches `pSrc->m_pElements` in `ebx` and `pSrc->m_nCount` in `esi` prior to mutating `pDst`.
 * 2. Calls `pDst->Allocate(nCount)` (`0x0059a2d0`, `__thiscall`) to ensure destination buffer capacity.
 * 3. Updates `pDst->m_nCount = nCount`.
 * 4. If `nCount > 0`, iterates `i` from `0` to `nCount - 1`, copying each 32-bit element from `pSrcElements[i]` into `pDst->m_pElements[i]`.
 * 
 * Edge Cases & Codegen:
 * Skips the copy loop cleanly when `nCount <= 0`. Because `pDst->m_pElements` may alias through the write, MSVC 7.1 (`/O2 /G7`) reloads `pDst->m_pElements` inside the loop body and increments the loop index via `add eax, 0x1` (Pentium 4 tuning).
 */

#include "je_common.h"

class CAuroraArrayList {
public:
    uint32_t* m_pElements;
    int32_t m_nCount;
    int32_t m_nArraySize;

    void Allocate(int32_t nSize);
};

void CopyAuroraArrayList(CAuroraArrayList* pDst, const CAuroraArrayList* pSrc) {
    uint32_t* pSrcElements = pSrc->m_pElements;
    int32_t nCount = pSrc->m_nCount;
    pDst->Allocate(nCount);
    pDst->m_nCount = nCount;
    for (int32_t i = 0; i < nCount; ++i) {
        pDst->m_pElements[i] = pSrcElements[i];
    }
}
