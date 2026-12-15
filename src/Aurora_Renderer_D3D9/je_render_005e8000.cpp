// Function: je_render_005e8000
// Address:  0x005e8000 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:51:13.484Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e8000
/*
 * Notes:
 * Subsystem & Role:
 * `CExoArrayList<Vector3>::operator=` is the copy-assignment operator for BioWare Aurora's dynamic array template instantiated with 12-byte elements (`Vector3` / 3-float vertex or spatial data) in `Aurora_Renderer_D3D9.cpp`. It reallocates the destination buffer as needed and performs an element-wise deep copy from the source list.
 * 
 * Parameters & Key Offsets:
 * - `__thiscall` method taking `const CExoArrayList<Vector3>& other` (callee cleans 4 bytes via `ret 0x4`) and returning `*this` in `eax`.
 * - `CExoArrayList<T>` layout:
 *   - `+0x00`: `T* m_pElements` (heap-allocated element buffer)
 *   - `+0x04`: `int m_nNum` (active element count)
 *   - `+0x08`: `int m_nArraySize` (allocated capacity)
 * - Calls `CExoArrayList<Vector3>::Allocate(int nSize)` (`0x59a1d0`) to ensure capacity for `other.m_nNum` elements.
 * 
 * Algorithm, Edge Cases & Codegen:
 * - Reads `int nCount = other.m_nNum`, resets `this->m_nNum = 0` so `Allocate(nCount)` does not preserve stale elements on reallocation, calls `Allocate(nCount)`, and assigns `this->m_nNum = nCount`.
 * - If `nCount > 0`, copies all `nCount` 12-byte elements (`m_pElements[i] = other.m_pElements[i]`) using three 32-bit dword moves per iteration with a `+0xC` byte-offset stride. Self-assignment is not explicitly guarded; resetting `m_nNum` before `Allocate` avoids unnecessary data retention when resizing.
 * - Caching `other.m_nNum` in a local variable (`nCount`) before `Allocate` allows MSVC 7.1 `/O2 /G7` to keep the count in `edi` across the call and lower the loop to a `sub edi, 1; jne` countdown with `ebp` saved only inside the loop body.
 */

#include "je_common.h"

template <class T>
class CExoArrayList {
public:
    T* m_pElements;
    int m_nNum;
    int m_nArraySize;

    void Allocate(int nSize);
    CExoArrayList<T>& operator=(const CExoArrayList<T>& other);
};

template <class T>
CExoArrayList<T>& CExoArrayList<T>::operator=(const CExoArrayList<T>& other) {
    int nCount = other.m_nNum;
    m_nNum = 0;
    Allocate(nCount);
    m_nNum = nCount;
    for (int i = 0; i < nCount; i++) {
        m_pElements[i] = other.m_pElements[i];
    }
    return *this;
}

template CExoArrayList<Vector3>& CExoArrayList<Vector3>::operator=(const CExoArrayList<Vector3>& other);
