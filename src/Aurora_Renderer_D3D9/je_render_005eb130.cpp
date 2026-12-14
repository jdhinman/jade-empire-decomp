// Function: je_render_005eb130
// Address:  0x005eb130 (47 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:50:56.928Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005eb130
/*
 * Notes:
 * CAuroraRenderer::SelectRenderTarget (Aurora_Renderer_D3D9.cpp, 47 bytes, __thiscall) selects an active renderer resource pointer from an embedded CExoArrayList-style pointer array by signed index, or clears the active pointer to NULL when the index is out of range.
 * 
 * Parameters & Layout:
 * - this (ECX): Pointer to a CAuroraRenderer (or D3D9 scene/pipeline manager) instance containing an embedded pointer array descriptor:
 *   - +0x48c (m_pRenderTargets): Pointer to contiguous array of 4-byte resource pointers.
 *   - +0x490 (m_nRenderTargetCount): Signed 32-bit element count.
 *   - +0x494 (m_nRenderTargetCapacity): Allocated capacity slot (standard CExoArrayList layout).
 *   - +0x498 (m_pActiveRenderTarget): Currently selected resource pointer.
 * - nIndex ([esp+0x4]): Signed 32-bit index into the pointer array.
 * 
 * Behavior & Invariants:
 * Checks 0 <= nIndex < m_nRenderTargetCount. When in bounds, loads m_pRenderTargets[nIndex] and stores it into m_pActiveRenderTarget (+0x498). When negative or >= count, sets m_pActiveRenderTarget to NULL without dereferencing m_pRenderTargets. Leaf routine with no allocations or side effects beyond updating +0x498.
 * 
 * Codegen Notes:
 * MSVC 7.1 /O2 emits test eax, eax; jl and cmp eax, [ecx+0x490]; jge targeting the else-block, tail-duplicating ret 0x4 on both the in-bounds and out-of-bounds branches with zero stack frame overhead.
 */

#include "je_common.h"

struct CAuroraRenderTarget;

class CAuroraRenderer {
public:
    uint8_t m_pad00[0x48c];
    CAuroraRenderTarget** m_pRenderTargets;
    int32_t m_nRenderTargetCount;
    int32_t m_nRenderTargetCapacity;
    CAuroraRenderTarget* m_pActiveRenderTarget;

    void SelectRenderTarget(int32_t nIndex);
};

void CAuroraRenderer::SelectRenderTarget(int32_t nIndex) {
    if (nIndex >= 0 && nIndex < m_nRenderTargetCount) {
        m_pActiveRenderTarget = m_pRenderTargets[nIndex];
    } else {
        m_pActiveRenderTarget = 0;
    }
}
