// Function: je_render_0064a250
// Address:  0x0064a250 (99 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:14:57.512Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064a250
/*
 * Notes:
 * CExoArrayList<void*>::Insert (VA 0x0064a250, 99 bytes, Aurora_Renderer_D3D9.cpp) inserts a pointer-sized element at an arbitrary index in a BioWare Aurora dynamic array, growing capacity geometrically when full.
 * 
 * Parameters & Layout:
 * - `this` (ECX, preserved in ESI): `CExoArrayList<T>` header (`m_pElements` at +0x00, `m_nNum` at +0x04, `m_nArraySize` at +0x08).
 * - `element` (stack +0x04): `const T&` reference to the 32-bit element to insert.
 * - `nIndex` (stack +0x08): Zero-based insertion position.
 * 
 * Algorithm & Side Effects:
 * 1. Computes `nRequired = m_nNum + 1`. If `nRequired > m_nArraySize`, initializes `nNewSize` to `m_nArraySize * 2` (or `8` if empty), doubles it while `nNewSize < nRequired`, and calls `Allocate(nNewSize)` (0x648350).
 * 2. Increments `m_nNum` and shifts elements `[nIndex .. oldNum - 1]` up by one slot in descending order (`i = oldNum` down to `nIndex + 1`).
 * 3. Writes `*(&element)` into `m_pElements[nIndex]`.
 * 
 * Modding & Codegen Notes:
 * This template instantiation is shared by renderer object/node lists. MSVC 7.1 reloads `m_pElements` on each shift iteration due to conservative pointer aliasing and spills `edi` only when the shift loop is entered (`push edi` / `pop edi` guarded by `jle`).
 */

#include "je_common.h"

template <class T>
class CExoArrayList {
public:
    T* m_pElements;
    int m_nNum;
    int m_nArraySize;

    void Allocate(int nSize);
    void Insert(const T& element, int nIndex);
};

template <class T>
void CExoArrayList<T>::Insert(const T& element, int nIndex) {
    int nRequired = m_nNum + 1;
    if (nRequired > m_nArraySize) {
        int nNewSize = m_nArraySize ? (m_nArraySize * 2) : 8;
        while (nNewSize < nRequired) {
            nNewSize *= 2;
        }
        Allocate(nNewSize);
    }
    int i = m_nNum;
    m_nNum = i + 1;
    for (; i > nIndex; --i) {
        m_pElements[i] = m_pElements[i - 1];
    }
    m_pElements[nIndex] = element;
}

template void CExoArrayList<void*>::Insert(void* const& element, int nIndex);
