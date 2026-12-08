// Function: je_crt_0046a050
// Address:  0x0046a050 (139 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T01:14:53.244Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0046a050
/*
 * Notes:
 * Purpose: an id-to-value map lookup implemented as a binary search on a sorted array of {int m_nKey; int m_nValue;} pairs (8 bytes each). The array is a CExoArrayList embedded at +0x4c in the owning object (count +0x4c, allocated +0x50, data +0x54). Signature: int Find(int nKey), __thiscall, ret 4. Returns the value for an exact key match, or -1 when not found or the list is empty. Invariants: the array MUST be sorted ascending by key, because insertions elsewhere maintain that order. Adding entries with a raw append breaks lookups silently. The value -1 is ambiguous: a stored value of -1 is indistinguishable from 'missing'. Midpoint is (hi + lo) >> 1, which cannot overflow for realistic counts. Every element access goes through the bounds-checked operator[], which calls g_pExoBase->m_pDebug->Assert(0x72b, "exoarraylist.h", 0) on an out-of-range index. It is non-fatal in release builds. Compiler notes (MSVC 2003 /O2): cache the mid key in a local, because a second read reshuffles ebx/edi. Using '>> 1' instead of '/ 2' gives the 'sar esi,1; js' fused negative check. Callers include 0x004e3db0, 0x00501f30, 0x00504c20, 0x00512310, 0x00512d70 and 0x00513900, so it is a widely used table helper.
 */

struct CExoDebug { void Assert(int nLine, const char* sFile, const char* sMessage); };
struct CExoBase { char m_aPad[8]; CExoDebug* m_pDebug; };
extern CExoBase* g_pExoBase;
struct CKeyValue { int m_nKey; int m_nValue; };
struct CKeyValueList {
    int m_nCount; int m_nAllocated; CKeyValue* m_pData;
    __forceinline CKeyValue& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) g_pExoBase->m_pDebug->Assert(0x72b, "exoarraylist.h", 0);
        return m_pData[nIndex];
    }
};
struct CLookupTable {
    char m_aPad[0x4c];
    CKeyValueList m_List;
    int Find(int nKey);
};
int CLookupTable::Find(int nKey)
{
    int nLow = 0;
    int nHigh = m_List.m_nCount;
    while (nLow < nHigh) {
        int nMid = (nHigh + nLow) >> 1;
        int nMidKey = m_List[nMid].m_nKey;
        if (nKey < nMidKey) nHigh = nMid;
        else if (nKey > nMidKey) nLow = nMid + 1;
        else return m_List[nMid].m_nValue;
    }
    return -1;
}
