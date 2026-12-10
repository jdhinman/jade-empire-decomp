// Function: je_render_005b1bd0
// Address:  0x005b1bd0 (101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:15:43.550Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b1bd0
/*
 * Notes:
 * CExoArrayList<void*>::AddUnique (VA 0x005b1bd0, 101 bytes, Aurora_Renderer_D3D9.cpp) appends a pointer-sized element to an Aurora dynamic array only if no matching element is already present.
 * 
 * Parameters & Layout:
 * - `this` (ECX, preserved in ESI): `CExoArrayList<T>` (`m_pElements` at +0x00, `m_nNum` at +0x04, `m_nArraySize` at +0x08).
 * - `element` (stack +0x04, EBP): `const T&` reference to the 32-bit value to add uniquely.
 * 
 * Algorithm & Side Effects:
 * 1. Inlines `Contains(element)`: scans `m_pElements[0 .. m_nNum - 1]` and counts matching entries in EDX without early exit. If the match count is non-zero, returns immediately without modifying the array.
 * 2. Inlines `Add(element)`: if `m_nNum == m_nArraySize`, computes new capacity `m_nArraySize ? m_nArraySize * 2 : 8` and calls `Allocate` (0x59a2d0).
 * 3. Writes `element` into `m_pElements[m_nNum]` and increments `m_nNum`.
 * 
 * Modding & Codegen Notes:
 * Used by the Aurora D3D9 renderer to track unique scene or resource pointers. Counting matches in `Contains` (instead of early-returning `true`) produces the exact branchless count-up loop with `lea ebx, [ebx+0]` 16-byte loop alignment emitted by MSVC 7.1.
 */

#include "je_common.h"

template <class T>
class CExoArrayList {
public:
    T* m_pElements;
    int m_nNum;
    int m_nArraySize;

    void Allocate(int nSize);

    int Contains(const T& element) {
        int nCount = 0;
        for (int i = 0; i < m_nNum; ++i) {
            if (m_pElements[i] == element) {
                nCount++;
            }
        }
        return nCount;
    }

    void Add(const T& element) {
        if (m_nNum == m_nArraySize) {
            Allocate(m_nArraySize ? (m_nArraySize * 2) : 8);
        }
        m_pElements[m_nNum++] = element;
    }

    void AddUnique(const T& element);
};

template <class T>
void CExoArrayList<T>::AddUnique(const T& element) {
    if (!Contains(element)) {
        Add(element);
    }
}

template void CExoArrayList<void*>::AddUnique(void* const& element);
