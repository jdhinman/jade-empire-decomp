// Function: je_render_00639f80
// Address:  0x00639f80 (276 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T13:16:43.875Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00639f80
/*
 * Notes:
 * ### Overview
 * `sub_00639f80` is `CExoArrayList<CElem8C>::Allocate(int32_t nSize)`, the array-reallocation method for a dynamic list of `0x8C`-byte polymorphic renderer objects (called from `sub_0063a1c0` and `sub_0063a860`).
 * 
 * ### Behavior
 * 1. Saves `pOld = m_pData` and computes `nCopy = min(nSize, m_nNum)`.
 * 2. If `nSize != 0`, allocates `new CElem8C[nSize]` (`nSize * 0x8C + 4` bytes with array cookie header, constructed via `_eh_vector_constructor_iterator`, `sub_006b2876`). If allocation fails (`NULL`), restores `m_pData = pOld` and returns without modifying `m_nAlloc`; otherwise sets `m_nAlloc = nSize`.
 * 3. If `nSize == 0`, sets `m_nAlloc = 0` and `m_pData = NULL`.
 * 4. Copies `nCopy` elements from `pOld` to `m_pData` via `CElem8C::operator=` (`sub_00635290`, stride `0x8C`).
 * 5. Frees `pOld` via `delete[] pOld` (invoking the virtual vector deleting destructor with flag `3` if the cookie count is non-zero, or raw `operator delete` on `pOld - 4` if zero).
 * 
 * ### Modding Notes
 * - `Allocate` does not update `m_nNum` even when shrinking (`nSize < m_nNum`); callers are responsible for updating `m_nNum` afterward.
 */

#include "je_common.h"

class CElem8C {
public:
    uint8_t m_data[0x88];

    CElem8C();
    virtual ~CElem8C();
    CElem8C& operator=(const CElem8C& rhs);
};

class CExoArrayList {
public:
    CElem8C* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;

    void Allocate(int32_t nSize);
};

void CExoArrayList::Allocate(int32_t nSize) {
    CElem8C* pOld = m_pData;
    int32_t nCopy = (nSize < m_nNum) ? nSize : m_nNum;
    if (nSize != 0) {
        m_pData = new CElem8C[nSize];
        if (m_pData) {
            m_nAlloc = nSize;
        } else {
            m_pData = pOld;
            return;
        }
    } else {
        m_nAlloc = 0;
        m_pData = 0;
    }
    for (int32_t i = 0; i < nCopy; ++i) {
        m_pData[i] = pOld[i];
    }
    if (pOld) {
        delete[] pOld;
    }
}
