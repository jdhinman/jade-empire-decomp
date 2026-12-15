// Function: je_render_005ab220
// Address:  0x005ab220 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:09:08.307Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ab220
/*
 * Notes:
 * CAuroraPointerList::Remove (an instantiation of the renderer's dynamic pointer array template in Aurora_Renderer_D3D9.cpp) removes the first matching 32-bit pointer element from a contiguous array and compacts the remaining entries in place. It uses __thiscall (this in ECX, single `void* const&` reference parameter on the stack cleaned by ret 4).
 * 
 * Struct layout and algorithm:
 * - Offset +0x0: `void** m_pElements` (pointer to heap-allocated element array).
 * - Offset +0x4: `int m_nNumElements` (active element count).
 * - First inlines `IndexOf(rElement)`: loads `m_nNumElements` into ESI and linearly scans `m_pElements[0 .. m_nNumElements - 1]` comparing each 32-bit element against `*(&rElement)` in EDI. If found, breaks with the matching index in EAX; otherwise sets EAX = -1 (`or eax, 0xffffffff`).
 * - Decrements `m_nNumElements` unconditionally (`lea edx, [esi-1]; mov [ecx+4], edx`) and runs a compaction loop `for (int i = nIndex; i < m_nNumElements; ++i) m_pElements[i] = m_pElements[i + 1];`, preserving element order.
 * 
 * Edge cases and invariants:
 * - Callers are expected to pass an element that is currently present in the array. Because `Remove` does not guard against `nIndex == -1` before decrementing `m_nNumElements`, calling it on a missing element when `m_nNumElements > 0` would start shifting at index -1 (`m_pElements[-1] = m_pElements[0]`), corrupting memory immediately preceding the buffer; when `m_nNumElements == 0`, `edx` becomes -1 so `cmp eax, edx` (`-1 >= -1`) skips the shift loop but leaves `m_nNumElements == -1`.
 * - Order of all surviving elements is preserved; allocated capacity is unchanged.
 */

#include "je_common.h"

class CAuroraPointerList {
public:
    void** m_pElements;
    int m_nNumElements;

    int IndexOf(void* const& rElement) const {
        for (int i = 0; i < m_nNumElements; ++i) {
            if (m_pElements[i] == rElement) {
                return i;
            }
        }
        return -1;
    }

    void Remove(void* const& rElement);
};

void CAuroraPointerList::Remove(void* const& rElement) {
    int nIndex = IndexOf(rElement);
    --m_nNumElements;
    for (int i = nIndex; i < m_nNumElements; ++i) {
        m_pElements[i] = m_pElements[i + 1];
    }
}
