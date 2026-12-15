// Function: je_render_0063d730
// Address:  0x0063d730 (74 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:27:42.940Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063d730
/*
 * Notes:
 * CExoArrayList<Vector4>::Add (VA 0x0063d730, 74 bytes, Aurora_Renderer_D3D9.cpp) appends a 16-byte POD element (such as `Vector4` or a 16-byte renderer record) to a BioWare `CExoArrayList<T>` dynamic array, growing capacity geometrically when full.
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `CExoArrayList<Vector4>*`): Dynamic array header (`__thiscall`, cleans 4 bytes via `ret 0x4`):
 *   - `+0x00`: `Vector4* m_pElements` (contiguous heap buffer of 16-byte elements).
 *   - `+0x04`: `int32_t m_nNum` (current active element count).
 *   - `+0x08`: `int32_t m_nArraySize` (allocated element capacity).
 * - `rElement` (`[esp+0x8]`, `const Vector4&`): Reference to the 16-byte value to copy-append.
 * 
 * Algorithm & Edge Cases:
 * 1. Compares `m_nNum == m_nArraySize`. When the buffer is full, calls `Allocate(m_nArraySize != 0 ? m_nArraySize * 2 : 8)` (`0x0063d590`) to initialize capacity to 8 elements or double the existing allocation.
 * 2. Computes destination address `&m_pElements[m_nNum]` (`m_pElements + (m_nNum << 4)`) and copies all 16 bytes from `rElement` via four 32-bit moves.
 * 3. Increments `m_nNum` by 1. Note: assumes `Allocate` succeeds and leaves `m_pElements` non-null; passing a reference to an element inside `m_pElements` itself is unsafe if reallocation occurs.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (`/O2 /Ob2 /Oy /G7`) saves `this` in `esi`, uses `add eax, eax` for doubling capacity, shifts `m_nNum` left by 4 (`shl eax, 4`) for 16-byte indexing, unrolls the 16-byte struct copy into four dword loads/stores, and increments `m_nNum` with `add DWORD PTR [esi+0x4], 0x1` under `/G7` tuning.
 */

#include "je_common.h"

template <class T>
class CExoArrayList {
public:
    T* m_pElements;
    int32_t m_nNum;
    int32_t m_nArraySize;

    void Allocate(int32_t nSize);
    void Add(const T& rElement);
};

template <class T>
void CExoArrayList<T>::Add(const T& rElement) {
    if (m_nNum == m_nArraySize) {
        Allocate(m_nArraySize != 0 ? m_nArraySize * 2 : 8);
    }
    m_pElements[m_nNum] = rElement;
    m_nNum++;
}

template void CExoArrayList<Vector4>::Add(const Vector4& rElement);
