// Function: je_crt_00478a00
// Address:  0x00478a00 (66 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:02:25.204Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00478a00
/*
 * Notes:
 * Role & Subsystem:
 * CExoIndexedList::GetEntryAt is a bounds-checked element accessor in the Aurora engine runtime layer (Engine_Runtime_CRT.cpp), invoked by animation/event lookup code to retrieve a 32-bit integer entry from an embedded CExoArrayList<int>.
 * 
 * Parameters & Data Structures:
 * - this (ECX): Pointer to the owning object containing a CExoArrayList<int> (m_aEntries) at offset +0x28:
 *   - +0x28: int m_nNumElements (active element count)
 *   - +0x2c: int m_nArraySize (allocated capacity)
 *   - +0x30: int* m_pElements (heap-allocated element buffer)
 * - nIndex (int, [esp+0x4]): Zero-based index to query.
 * - g_pExoBase (CExoBase*, VA 0x0076c588): Global engine base pointer whose m_pExoDebug (+0x8) handles assertion reporting.
 * - Return value (int, EAX): The element at m_aEntries[nIndex] if nIndex < m_nNumElements, or -1 (0xFFFFFFFF) otherwise.
 * 
 * Algorithm & Side Effects:
 * Compares nIndex against m_aEntries.m_nNumElements. If nIndex >= m_nNumElements, immediately returns -1. Otherwise invokes the inlined CExoArrayList::operator[], which verifies 0 <= nIndex < m_nNumElements and calls CExoDebug::Assert(0x72b, "../commoninclude\\exobase.h", NULL) (VA 0x006531f0) if violated, then returns m_pElements[nIndex].
 * 
 * Edge Cases & Codegen:
 * A negative nIndex passes the outer nIndex < m_nNumElements guard, triggers the inlined ExoDebug assertion, and still indexes m_pElements[nIndex]. Compiled under MSVC 2003 (/O2) as __thiscall (ret 0x4), preserving esi/edi and placing the -1 fallback epilogue (or eax, 0xffffffff) at the tail.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* pFileName, const char* pMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CExoIntArray {
    int m_nNumElements;
    int m_nArraySize;
    int* m_pElements;

    int& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CExoIndexedList {
public:
    unsigned char m_pad00[0x28];
    CExoIntArray m_aEntries;

    int GetEntryAt(int nIndex);
};

int CExoIndexedList::GetEntryAt(int nIndex) {
    if (nIndex < m_aEntries.m_nNumElements) {
        return m_aEntries[nIndex];
    }
    return -1;
}
