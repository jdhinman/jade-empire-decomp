// Function: je_crt_0050f160
// Address:  0x0050f160 (166 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:30:59.490Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050f160
/*
 * Notes:
 * RemoveTrackedAllocation (0x0050f160, 166 bytes, __cdecl, 1 stack arg, plain ret) removes a matching allocation entry from the global Aurora tracked-allocation list and decrements the global tracked-byte total accordingly.
 * 
 * Parameters & data layout:
 * - pAddress (void*, [esp+4]): pointer key to locate in the tracked allocation table.
 * - STrackedAllocation (12 bytes): m_nTag (+0x00), m_pAddress (+0x04), m_nSize (+0x08).
 * - g_aTrackedAllocations (CExoArrayList<STrackedAllocation> at 0x0076cae4): m_nNum at +0x00, m_nArraySize at +0x04, m_pElement at +0x08.
 * - g_nTotalTrackedBytes (uint32_t at 0x0076cadc): cumulative size of active tracked allocations.
 * - g_pExoBase->m_pDebug (+0x08): receives bounds-check assertions for "../commoninclude\\exobase.h" line 0x72B.
 * 
 * Algorithm & side effects:
 * 1. Snapshots nCount = g_aTrackedAllocations.m_nNum; returns immediately if nCount <= 0.
 * 2. Scans i from 0 to nCount - 1 using bounds-checked operator[], comparing g_aTrackedAllocations[i].m_pAddress == pAddress.
 * 3. On the first match, subtracts g_aTrackedAllocations[i].m_nSize from g_nTotalTrackedBytes, calls g_aTrackedAllocations.DelIndex(i) (0x0050f0d0), and returns.
 * 
 * Compiler codegen:
 * - Caching nCount in EBX preserves the loop bound while EAX tracks m_nNum across the bounds checks.
 * - MSVC 7.1 strength-reduces the 12-byte element offset into EDI (`add edi, 0xc`) and uses `test edi, edi` for the negative-index check inside the loop, while emitting `lea eax, [esi+esi*2]` for the post-match access.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

struct STrackedAllocation {
    uint32_t m_nTag;     // +0x00
    void* m_pAddress;    // +0x04
    uint32_t m_nSize;    // +0x08
};

template <typename T>
struct CExoArrayList {
    int m_nNum;        // +0x00
    int m_nArraySize;  // +0x04
    T* m_pElement;     // +0x08

    void DelIndex(int nIndex);

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

extern uint32_t g_nTotalTrackedBytes;
extern CExoArrayList<STrackedAllocation> g_aTrackedAllocations;

void RemoveTrackedAllocation(void* pAddress) {
    int nCount = g_aTrackedAllocations.m_nNum;
    for (int i = 0; i < nCount; ++i) {
        if (g_aTrackedAllocations[i].m_pAddress == pAddress) {
            g_nTotalTrackedBytes -= g_aTrackedAllocations[i].m_nSize;
            g_aTrackedAllocations.DelIndex(i);
            return;
        }
    }
}
