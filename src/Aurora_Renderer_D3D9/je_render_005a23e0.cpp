// Function: je_render_005a23e0
// Address:  0x005a23e0 (123 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:53:45.249Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a23e0
/*
 * Notes:
 * Role/Subsystem:
 * Part of the Aurora D3D9 renderer's dynamic array utilities (`CAurPairArray::Allocate` in `Aurora_Renderer_D3D9.cpp`). Reallocates the backing buffer of an 8-byte-element array to `nNewSize` entries, preserving up to `min(m_nCount, nNewSize)` existing elements and freeing the previous allocation.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CAurPairArray*` in `ecx` (preserved in `esi`).
 * - `nNewSize` (`int`, `[esp+0x4]`, kept in `ebx`): desired new element capacity (`ret 0x4`).
 * - `+0x00` (`m_pData`, `CAurPair8*`): heap-allocated element buffer (8 bytes per entry).
 * - `+0x04` (`m_nCount`, `int`): current active element count.
 * - `+0x08` (`m_nAllocated`, `int`): current allocated capacity.
 * 
 * Algorithm & Side Effects:
 * 1. Saves `pOldData = m_pData` and computes `nCopyCount = min(m_nCount, nNewSize)`.
 * 2. If `nNewSize != 0`, allocates `nNewSize * 8` bytes via `operator new` (`0x6b27aa`). If allocation returns `NULL`, restores `m_pData = pOldData` and returns without modifying `m_nAllocated` or freeing `pOldData`. Otherwise updates `m_nAllocated = nNewSize`.
 * 3. If `nNewSize == 0`, clears `m_nAllocated = 0` and `m_pData = 0`.
 * 4. Copies `nCopyCount` 8-byte elements from `pOldData` into `m_pData` via two 32-bit `mov`s per element, then frees `pOldData` via `operator delete` (`0x6b2306`) if non-null.
 * 
 * Modding & Codegen Notes:
 * Standard Aurora `CExoArrayList::Allocate` pattern specialized for an 8-byte POD struct (two 32-bit fields, trivial ctor/dtor). Note `m_nCount` is not updated here when shrinking; callers manage `m_nCount` separately.
 */

struct CAurPair8 {
    int m_nFirst;
    int m_nSecond;
};

class CAurPairArray {
public:
    CAurPair8* m_pData;
    int m_nCount;
    int m_nAllocated;

    void Allocate(int nNewSize);
};

void CAurPairArray::Allocate(int nNewSize) {
    CAurPair8* pOldData = m_pData;
    int nCopyCount = (nNewSize < m_nCount) ? nNewSize : m_nCount;
    if (nNewSize != 0) {
        m_pData = new CAurPair8[nNewSize];
        if (m_pData != 0) {
            m_nAllocated = nNewSize;
        } else {
            m_pData = pOldData;
            return;
        }
    } else {
        m_nAllocated = 0;
        m_pData = 0;
    }
    for (int i = 0; i < nCopyCount; ++i) {
        m_pData[i] = pOldData[i];
    }
    if (pOldData) {
        delete[] pOldData;
    }
}
