// Function: je_crt_0054bd00
// Address:  0x0054bd00 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:22:52.381Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054bd00
/*
 * Notes:
 * Subsystem & Role:
 * Aurora template container indexed accessor (CExoArrayList<T>::operator[] instantiation for a 708-byte / 0x2C4 element record, originating from ../commoninclude\exobase.h line 0x72B / 1835, __thiscall, 1 stack argument, ret 0x4). Provides bounds-checked element reference retrieval into a contiguous heap array.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CExoRecordArray / CExoArrayList<T> container; +0x00 int m_nCount (active element count), +0x04 int m_nAllocated (capacity), +0x08 T* m_pElements (element buffer pointer, element stride 0x2C4 / 708 bytes).
 * - nIndex (stack +0x4): Signed 32-bit zero-based element index.
 * - g_pExoBase->m_pExoDebug (+0x08): Engine debug assert handler.
 * 
 * Algorithm & Side Effects:
 * 1. Checks whether nIndex < 0 or nIndex >= m_nCount.
 * 2. On out-of-bounds access, invokes CExoDebug::Assert(0x72B, "../commoninclude\\exobase.h", NULL) as a non-fatal diagnostic hook and continues.
 * 3. Computes &m_pElements[nIndex] (m_pElements + nIndex * 708) and returns the element reference in EAX.
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) strength-reduces multiplication by 708 (4 * 3 * 59) into shift/sub/add/lea instructions: (((n << 4) - n) * 4 - n) * 3 * 4, avoiding IMUL. Caching pDebug in a local pointer emits mov eax, ds:<addr>; mov ecx, [eax+0x8] to match the original register allocation.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* pszFile, const char* pszMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CExoRecord708 {
    unsigned char m_data[0x2c4];
};

class CExoRecordArray {
public:
    int m_nCount;
    int m_nAllocated;
    CExoRecord708* m_pElements;

    CExoRecord708& GetElementAt(int nIndex);
};

CExoRecord708& CExoRecordArray::GetElementAt(int nIndex) {
    if (nIndex < 0 || nIndex >= m_nCount) {
        CExoDebug* pDebug = g_pExoBase->m_pExoDebug;
        pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
    }
    return m_pElements[nIndex];
}
