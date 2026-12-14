// Function: je_crt_0049c940
// Address:  0x0049c940 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:07:51.066Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0049c940
/*
 * Notes:
 * CExoPointerArray::GetElementAt30 (0x0049c940, 50 bytes, Engine_Runtime_CRT.cpp) is a specialized bounds-checked array element accessor that retrieves index 30 (`0x1e`, byte offset `0x78` in a 4-byte-element buffer) from an Aurora/Odyssey dynamic pointer array container, firing a BioWare `CExoDebug::Assert` diagnostic if the container has 30 or fewer elements.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, __thiscall): Pointer to the dynamic array container.
 *   - `+0x04` (`m_nNumElements`): Signed 32-bit count of active elements.
 *   - `+0x08` (`m_nAllocatedSize`): Allocated capacity.
 *   - `+0x0c` (`m_pElements`): Pointer to contiguous array of 4-byte elements (`void**`).
 * - Global `g_pExoBase` (`0x0076c588`): Global `CExoBase` singleton whose `+0x08` field (`m_pcExoDebug`) points to the `CExoDebug` logging/assertion subsystem.
 * 
 * Algorithm & Side Effects:
 * Checks `m_nNumElements <= 30`. If out of bounds, invokes `g_pExoBase->m_pcExoDebug->Assert(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", NULL)` (`0x006531f0`, line `0x72b`), then still reads and returns `m_pElements[30]`. When in bounds, skips the assertion and directly returns `m_pElements[30]`.
 * 
 * Edge Cases & Codegen:
 * Because the assertion does not abort execution in release builds, an out-of-bounds call will still dereference `m_pElements[30]`. Under MSVC 7.1 `/O2`, placing `return m_pElements[30];` in both the assertion branch and the fallthrough reproduces the exact duplicated epilogue (`mov ecx, [esi+0xc]` after the assert call vs `mov edx, [esi+0xc]` on the fast path), matching all 18 instructions and 50 bytes.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* pFileName, const char* pMessage);
};

class CExoBase {
public:
    uint32_t   m_nReserved0;
    uint32_t   m_nReserved4;
    CExoDebug* m_pcExoDebug;
};

extern CExoBase* g_pExoBase;

class CExoPointerArray {
public:
    uint32_t m_nReserved0;
    int      m_nNumElements;
    int      m_nAllocatedSize;
    void**   m_pElements;

    void* GetElementAt30();
};

void* CExoPointerArray::GetElementAt30() {
    if (m_nNumElements <= 30) {
        g_pExoBase->m_pcExoDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        return m_pElements[30];
    }
    return m_pElements[30];
}
