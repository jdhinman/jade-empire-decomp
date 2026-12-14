// Function: je_crt_00643c20
// Address:  0x00643c20 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:55:33.872Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643c20
/*
 * Notes:
 * Subsystem & Role:
 * Buffer/array release and reset method (`CMemoryBuffer::Clear`) in Engine_Runtime_CRT.cpp. Frees the heap-allocated backing buffer at offset `+0x4` if non-null, then zeroes the data pointer, element count, and capacity fields.
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): Pointer to the `CMemoryBuffer` object.
 *   - Offset `+0x00` (`void* m_pHeader`): Leading vtable pointer or header field (untouched).
 *   - Offset `+0x04` (`void* m_pData`): Heap-allocated backing memory pointer.
 *   - Offset `+0x08` (`unsigned int m_nCount`): Current element count / used size.
 *   - Offset `+0x0c` (`unsigned int m_nCapacity`): Allocated buffer capacity.
 * 
 * Algorithm & Side Effects:
 * 1. Saves `this` in `esi` and loads `m_pData` (`[esi+0x4]`).
 * 2. If `m_pData != NULL`, calls the CRT `free` / `operator delete` routine (`__cdecl`, 4-byte caller stack cleanup `add esp, 4`).
 * 3. Unconditionally zeroes `m_pData`, `m_nCount`, and `m_nCapacity` (`+0x4`, `+0x8`, `+0xc`).
 * 4. Restores `esi` and returns.
 * 
 * Edge Cases & Codegen Details:
 * - Safe to call repeatedly on an already-cleared buffer (`m_pData == NULL` skips the deallocation call while still ensuring count and capacity are zeroed).
 * - MSVC 7.1 (/O2) emits immediate zero stores (`mov DWORD PTR [esi+disp], 0`) for the three fields after the branch merge, matching all 13 instructions with zero stack delta.
 */

extern "C" void FreeBuffer(void* pBlock);

class CMemoryBuffer {
public:
    void* m_pHeader;
    void* m_pData;
    unsigned int m_nCount;
    unsigned int m_nCapacity;

    void Clear();
};

void CMemoryBuffer::Clear() {
    if (m_pData != 0) {
        FreeBuffer(m_pData);
    }
    m_pData = 0;
    m_nCount = 0;
    m_nCapacity = 0;
}
