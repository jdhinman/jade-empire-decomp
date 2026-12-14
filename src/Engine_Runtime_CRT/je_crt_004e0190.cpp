// Function: je_crt_004e0190
// Address:  0x004e0190 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:59:39.156Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e0190
/*
 * Notes:
 * Signed bounds-checked pointer table accessor (CPointerTable::GetEntryAt) in the BioWare engine runtime that returns the pointer stored at nIndex in an embedded CExoArrayList, or nullptr when out of range.
 * 
 * Parameters and struct layout:
 * - this (ECX, preserved in ESI): pointer to the table container.
 * - nIndex ([esp+0xC] after push esi; push edi): signed 32-bit zero-based element index.
 * - Offset +0x10 (m_aEntries.m_nCount): signed 32-bit element count of the embedded array list.
 * - Offset +0x18 (m_aEntries.m_ppData): pointer to the contiguous array of 32-bit entry pointers.
 * 
 * Algorithm and codegen:
 * - Initializes EAX to 0 (xor eax, eax) and validates 0 <= nIndex < m_nCount before indexing m_aEntries[nIndex].
 * - Because CExoArrayList::operator[] contains an inlined bounds assertion (g_pExoBase->m_pDebug->Assert), the outer bounds check renders the assertion call unreachable; MSVC 7.1 dead-code-eliminates the call after register coloring has already preserved this in ESI and nIndex in EDI, producing push esi / push edi in an otherwise leaf function.
 * - Restores EDI and ESI and returns via ret 0x4 (__thiscall). Safely returns nullptr for negative or out-of-range indices.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CEntryArray {
    int m_nCount;
    int m_nCapacity;
    void** m_ppData;

    __forceinline void* operator[](int nIndex)
    {
        if (nIndex < 0 || nIndex >= m_nCount)
        {
            g_pExoBase->m_pDebug->Assert(0x72b, "ExoArrayList.h", 0);
        }
        return m_ppData[nIndex];
    }
};

class CPointerTable {
public:
    unsigned char m_pad00[0x10];
    CEntryArray m_aEntries;

    void* GetEntryAt(int nIndex);
};

void* CPointerTable::GetEntryAt(int nIndex)
{
    void* pResult = 0;
    if (nIndex >= 0 && nIndex < m_aEntries.m_nCount)
    {
        pResult = m_aEntries[nIndex];
    }
    return pResult;
}
