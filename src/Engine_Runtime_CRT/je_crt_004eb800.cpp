// Function: je_crt_004eb800
// Address:  0x004eb800 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:21:14.400Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004eb800
/*
 * Notes:
 * Extracts and removes an element at a given index from an embedded `CExoArrayList`-style pointer array (`CRuntimeInventoryOwner::TakeItemAt`), returning the removed pointer to the caller.
 * 
 * Signature & ABI (`__thiscall`, `this` in ECX, callee cleans 4 bytes via `ret 0x4`):
 * - `nIndex` (`[esp+0x10]` after `push ebx; push esi; push edi`): signed 32-bit index into `m_itemList`.
 * - Returns `void*` in `EAX`: the pointer previously stored at `m_itemList[nIndex]`.
 * 
 * Struct layout & algorithm:
 * - `this+0xa10` (`m_itemList`): embedded `CExoItemArray` (`+0x00` `m_nCount`, `+0x04` `m_nAllocated`, `+0x08` `m_pElements`).
 * - Invokes the inlined `operator[]` from `exobase.h` line `0x72b` (1835): if `nIndex < 0 || nIndex >= m_nCount`, calls `g_pExoBase->m_pExoDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0)` (`g_pExoBase` at `0x0076c588`, `m_pExoDebug` at `+0x08`, `Assert` at `0x006531f0`).
 * - Reads `m_pElements[nIndex]` into `ebx`, then calls `m_itemList.RemoveAt(nIndex)` (`0x00471480`) to shift/compact the array, and returns `ebx` in `eax`.
 * 
 * Codegen note: `ebx`, `esi` (`&m_itemList`), and `edi` (`nIndex`) are preserved across both `Assert` and `RemoveAt`, allowing `pItem` to survive the removal call without a stack spill.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLineNumber, const char* szFileName, const char* szMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CExoItemArray {
public:
    int32_t m_nCount;
    int32_t m_nAllocated;
    void** m_pElements;

    void*& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void RemoveAt(int32_t nIndex);
};

class CRuntimeInventoryOwner {
public:
    uint8_t m_pad000[0xa10];
    CExoItemArray m_itemList;

    void* TakeItemAt(int32_t nIndex);
};

void* CRuntimeInventoryOwner::TakeItemAt(int32_t nIndex) {
    void* pItem = m_itemList[nIndex];
    m_itemList.RemoveAt(nIndex);
    return pItem;
}
