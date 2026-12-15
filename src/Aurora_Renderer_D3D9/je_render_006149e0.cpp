// Function: je_render_006149e0
// Address:  0x006149e0 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:03:56.448Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006149e0
/*
 * Notes:
 * Removes the first occurrence of a 32-bit value from a BioWare `CExoArrayList<uint32_t>` dynamic array (`CExoArrayListUInt32::Remove`, VA `0x006149e0`, 77 bytes, used by renderer/resource callers at `0x60db00`, `0x615550`, and `0x64cb90`).
 * 
 * Parameters & Layout:
 * - `__thiscall` (`this` = `CExoArrayListUInt32*` in `ECX`, 1 stack argument `const uint32_t& t`, `ret 0x4`).
 * - Offset `0x00`: `uint32_t* m_pElement` — heap-allocated contiguous element buffer.
 * - Offset `0x04`: `int m_nNum` — current element count.
 * - Offset `0x08`: `int m_nArraySize` — allocated element capacity (unmodified by `Remove`).
 * 
 * Algorithm & Side Effects:
 * 1. Checks `m_nNum > 0`; if empty, returns immediately without touching `EDI`.
 * 2. Dereferences `t` into `EDI` and linearly scans `m_pElement[0 .. m_nNum - 1]` for the first element equal to `t`.
 * 3. If no match is found, returns without modifying the list.
 * 4. On the first match at index `i`, invokes inlined `DelIndex(i)`:
 *    - Verifies `i >= 0` (`test eax, eax; jl`), decrements `m_nNum` by 1, and shifts trailing elements `m_pElement[j] = m_pElement[j + 1]` for `j = i .. m_nNum - 1` to preserve element order.
 * 
 * Edge Cases & Codegen:
 * - Only removes the first matching element (does not continue scanning for duplicates) and does not shrink `m_nArraySize`.
 * - Inlining `DelIndex(i)` with its `if (nIndex >= 0)` guard explains why MSVC 7.1 `/O2` retains the `test eax, eax; jl` check after the search loop and reloads `m_nNum` from `[ecx+0x4]` on each loop iteration due to potential aliasing with `m_pElement`.
 */

#include "je_common.h"

class CExoArrayListUInt32 {
public:
    uint32_t* m_pElement;
    int m_nNum;
    int m_nArraySize;

    void DelIndex(int nIndex) {
        if (nIndex >= 0) {
            m_nNum--;
            for (int i = nIndex; i < m_nNum; i++) {
                m_pElement[i] = m_pElement[i + 1];
            }
        }
    }

    void Remove(const uint32_t& t);
};

void CExoArrayListUInt32::Remove(const uint32_t& t) {
    for (int i = 0; i < m_nNum; i++) {
        if (m_pElement[i] == t) {
            DelIndex(i);
            return;
        }
    }
}
