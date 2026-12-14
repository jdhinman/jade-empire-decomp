// Function: je_crt_00405b00
// Address:  0x00405b00 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:50:47.332Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00405b00
/*
 * Notes:
 * Bounds-checked element accessor (CGameRecordArray::GetAt) for a dynamic array container storing 188-byte (0xBC) records in the BioWare Aurora engine.
 * 
 * Parameters and struct layout:
 * - this (ECX): pointer to the array container.
 * - nIndex ([esp+0x4]): unsigned 32-bit zero-based element index.
 * - Offset +0x00 (m_pElements): pointer to the contiguous array of 0xBC-byte SGameRecordEntry structures.
 * - Offset +0x04 (m_nCount): unsigned 32-bit element count used for upper-bound validation.
 * 
 * Algorithm and codegen:
 * - Compares nIndex against m_nCount using an unsigned comparison (cmp eax, [ecx+0x4]; jae).
 * - If nIndex >= m_nCount, branches to the out-of-bounds epilogue that zeroes EAX (xor eax, eax) and returns nullptr.
 * - Otherwise computes the element offset nIndex * 188 without an imul instruction using strength reduction: edx = nIndex * 3 (lea edx, [eax+eax*2]), edx <<= 4 (nIndex * 48), edx -= nIndex (nIndex * 47), and lea eax, [base + edx*4] (nIndex * 188 = 0xBC), returning with ret 0x4.
 */

struct SGameRecordEntry {
    unsigned char m_data[0xBC];
};

class CGameRecordArray {
public:
    SGameRecordEntry* m_pElements;
    unsigned int m_nCount;

    SGameRecordEntry* GetAt(unsigned int nIndex);
};

SGameRecordEntry* CGameRecordArray::GetAt(unsigned int nIndex)
{
    if (nIndex < m_nCount)
    {
        return &m_pElements[nIndex];
    }
    return 0;
}
