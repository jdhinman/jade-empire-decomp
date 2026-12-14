// Function: je_render_00617840
// Address:  0x00617840 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:22:46.871Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00617840
/*
 * Notes:
 * Role & Subsystem:
 * Indexed element removal method (CAurPointerArray::RemoveAt, matching the Aurora CExoArrayList<T>::DelIndex pattern) in Aurora_Renderer_D3D9.cpp. Invoked by D3D9 vertex/index buffer pool managers and renderer resource lists to remove an entry at a given index while preserving element order.
 * 
 * Parameters & Struct Layout:
 * - Calling convention: __thiscall (this in ECX, 1 stack argument, ret 0x4).
 * - nIndex (int32_t, [esp+0x4]): zero-based index of the 4-byte element to delete.
 * - Container layout: m_pElements (void**) at offset +0x00, m_nCount (int32_t) at offset +0x04, m_nCapacity (int32_t) at offset +0x08.
 * 
 * Algorithm & Edge Cases:
 * Unconditionally decrements m_nCount by 1, then shifts elements `[nIndex + 1 .. m_nCount]` down by one slot (`m_pElements[i] = m_pElements[i + 1]`) for `i` from `nIndex` up to `m_nCount - 1`. Performs no bounds validation on nIndex; removing the last element skips the shift loop entirely. Does not shrink or reallocate the backing buffer.
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 (/O2 /G7), which emits `add DWORD PTR [ecx+4], -1` and `add eax, 1` instead of `dec`/`inc` to avoid Pentium 4 partial-flags stalls. Because writes through `m_pElements` may alias `this` in the absence of restrict, MSVC reloads `m_pElements` from `[ecx]` and `m_nCount` from `[ecx+4]` on every loop iteration, saving ESI only when the loop executes.
 */

#include "je_common.h"

class CAurPointerArray {
public:
    void** m_pElements;
    int32_t m_nCount;
    int32_t m_nCapacity;

    void RemoveAt(int32_t nIndex);
};

void CAurPointerArray::RemoveAt(int32_t nIndex) {
    this->m_nCount--;
    for (int32_t i = nIndex; i < this->m_nCount; ++i) {
        this->m_pElements[i] = this->m_pElements[i + 1];
    }
}
