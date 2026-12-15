// Function: je_crt_0050f280
// Address:  0x0050f280 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:02:41.097Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050f280
/*
 * Notes:
 * ClearTrackedAllocations (VA 0x0050f280, 77 bytes, Engine_Runtime_CRT.cpp) drains and releases the global tracked-allocation registry stored in a CExoArrayList<CTrackedAllocationEntry> during engine teardown/reset (called from the main engine shutdown path).
 * 
 * Data structures and globals:
 * - g_TrackedAllocations (at 0x0076cae4): CExoArrayList<CTrackedAllocationEntry> laid out as { int m_nCount (+0x00), int m_nAllocated (+0x04), CTrackedAllocationEntry* m_pElements (+0x08) }.
 * - CTrackedAllocationEntry (12 bytes): { int m_nTag (+0x00), void* m_pAddress (+0x04), uint32_t m_nSizeBytes (+0x08) }.
 * - g_pExoBase (at 0x0076c588): pointer to CExoBase, holding CExoDebug* m_pDebug at offset +0x08.
 * 
 * Algorithm and side effects:
 * 1. Loops while g_TrackedAllocations.m_nCount > 0. Each iteration indexes element 0 via CExoArrayList::operator[](0), reads m_pAddress (+0x04), and calls UnregisterTrackedAllocation (VA 0x0050f160), which locates the entry, subtracts m_nSizeBytes from the global tracked-bytes counter (0x0076cadc), and removes the element from the array list.
 * 2. Once the list is empty, calls CExoArrayList::Free() (inlined): if m_pElements is non-null, invokes operator delete[] (VA 0x006b2306) on the buffer and zeroes m_pElements and m_nAllocated.
 * 3. Unconditionally zeroes m_nCount before returning.
 * 
 * Edge cases and invariants:
 * - If m_nCount <= 0 on entry, the drain loop is skipped completely, though m_pElements is still freed if a previously allocated backing buffer remains non-null.
 * - UnregisterTrackedAllocation must decrement m_nCount on each call; otherwise the while loop would not terminate.
 * 
 * Compiler codegen notes (MSVC .NET 2003 /O2):
 * - Inlining CExoArrayList::operator[](0) with its real CExoDebug::Assert bounds check (if (nIndex < 0 || nIndex >= m_nCount) g_pExoBase->m_pDebug->Assert(1835, "../commoninclude\\exobase.h", 0)) is essential: the optimizer proves 0 < m_nCount inside the while loop and eliminates the assert branch, yet the eliminated __thiscall assert block suppresses the 16-byte loop-header alignment NOP (lea esp, [esp+0x0]) and shifts the loop body's scratch register coloring from eax/ecx to ecx/edx.
 * - Zero is cached in callee-saved esi (xor esi, esi) and reused for all comparisons and the final null/zero stores.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLineNumber, const char* sFileName, const char* sMessage);
};

class CExoBase {
public:
    int m_nReserved0;
    int m_nReserved4;
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CTrackedAllocationEntry {
    int m_nTag;
    void* m_pAddress;
    uint32_t m_nSizeBytes;
};

template <class T>
class CExoArrayList {
public:
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex)
    {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(1835, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void Free()
    {
        if (m_pElements != 0) {
            delete[] m_pElements;
            m_pElements = 0;
            m_nAllocated = 0;
        }
        m_nCount = 0;
    }
};

extern CExoArrayList<CTrackedAllocationEntry> g_TrackedAllocations;

extern "C" void UnregisterTrackedAllocation(void* pAddress);

void ClearTrackedAllocations()
{
    while (g_TrackedAllocations.m_nCount > 0) {
        UnregisterTrackedAllocation(g_TrackedAllocations[0].m_pAddress);
    }
    g_TrackedAllocations.Free();
}
