// Function: je_res_00657b60
// Address:  0x00657b60 (260 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:43:19.502Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00657b60
/*
 * Notes:
 * CExoResManInternal::Release decrements the demand reference count on an Aurora Engine CRes resource handle and either immediately frees its data or schedules it on the deferred free list, unloading its backing encapsulated key table when no references remain.
 * 
 * Parameters and struct layout:
 * - `this` (`CExoResManInternal*`):
 *   - `+0x40` (`CExoLinkedListRes m_lToBeFreed`): deferred free queue for cached resources awaiting eviction.
 * - `pRes` (`CRes*`):
 *   - `+0x04` (`uint16_t m_nDemands`): active demand reference count.
 *   - `+0x08` (`uint32_t m_nID`): packed resource ID whose top two bits (`0xc0000000`) encode the storage location (`0x40000000` = encapsulated/ERF/RIM key table).
 *   - `+0x0c` (`uint32_t` bitfield): lower 8 bits hold status flags; bit 8 (`+0x0d` bit 0, `m_bInFreeList`) indicates whether the resource is already flagged for immediate eviction or queued in `m_lToBeFreed`.
 * - `CKeyTableEntry`: `+0x08` (`int32_t m_nOpenCount`), `+0x0c` (`int32_t m_bCanUnload`), `+0x2c` (`CExoString m_sName`), `+0x4c` (`CExoPackedFile** m_ppPackedFiles`, with `int32_t m_nAsyncRefCount` at `+0x1c` and virtual `ReleaseReference()` at vtable `+0x0c`).
 * 
 * Algorithm and side effects:
 * If `pRes` is null, returns `-1`. For encapsulated resources (`(m_nID & 0xc0000000) == 0x40000000`), resolves `pKeyEntry = GetKeyTableEntry(pRes)` (`0x655c70`) and triggers an assertion via `g_pExoBase->m_pDebug->AssertFail(0xfa4, ".\\exoresman.cpp", "Trying to free a CRes that failed to demand!")` if null. If `m_nDemands > 1`, post-decrements and returns the prior demand count; if `m_nDemands <= 0`, returns `-1`. When the final demand drops to `0`, releases the backing packed file reference (for encapsulated IDs), sets `m_nDemands = 0`, and either calls `FreeResourceData(pRes, 0)` (`0x657aa0`) clearing `m_bInFreeList` or appends `pRes` to `m_lToBeFreed` (`0x654a60`) setting `m_bInFreeList = 1`. In both paths, if `pKeyEntry` is unloadable with `m_nOpenCount <= 0` and `m_nAsyncRefCount <= 0`, invokes `UnloadKeyTable(&pKeyEntry->m_sName)` (`0x657860`) and returns `0`.
 * 
 * Compiler codegen notes:
 * Modeling `+0x0c..+0x0d` as a 32-bit `uint32_t` bitfield (`m_nFlags : 8; m_bInFreeList : 1;`) and checking `m_nDemands <= 0` causes MSVC 7.1 `/O2 /G7` to allocate `this` to `ebx` (instead of `ebp`) and emit `test cx, cx; ja`, matching all 94 instructions with `stack_delta == 0`.
 */

#include "je_common.h"

struct CExoDebug {
    void AssertFail(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CExoPackedFile {
    uint8_t m_pad04[0x18];
    int32_t m_nAsyncRefCount;

    virtual void Method00();
    virtual void Method04();
    virtual void Method08();
    virtual void ReleaseReference();
};

struct CKeyTableEntry {
    uint8_t m_pad00[0x8];
    int32_t m_nOpenCount;
    int32_t m_bCanUnload;
    uint8_t m_pad10[0x1c];
    CExoString m_sName;
    uint8_t m_pad34[0x18];
    CExoPackedFile** m_ppPackedFiles;
};

struct CRes {
    uint8_t m_pad00[0x4];
    uint16_t m_nDemands;
    uint16_t m_nRequests;
    uint32_t m_nID;
    uint32_t m_nFlags : 8;
    uint32_t m_bInFreeList : 1;
};

struct CExoLinkedListRes {
    void AddTail(CRes* pRes);
};

struct CExoResManInternal {
    uint8_t m_pad00[0x40];
    CExoLinkedListRes m_lToBeFreed;

    CKeyTableEntry* GetKeyTableEntry(CRes* pRes);
    void FreeResourceData(CRes* pRes, int32_t bFlag);
    void UnloadKeyTable(CExoString* pName);
    int32_t Release(CRes* pRes);
};

int32_t CExoResManInternal::Release(CRes* pRes) {
    if (!pRes) {
        return -1;
    }

    CKeyTableEntry* pKeyEntry = 0;
    if ((pRes->m_nID & 0xc0000000) == 0x40000000) {
        pKeyEntry = GetKeyTableEntry(pRes);
        if (!pKeyEntry) {
            g_pExoBase->m_pDebug->AssertFail(
                0xfa4,
                ".\\exoresman.cpp",
                "Trying to free a CRes that failed to demand!");
        }
    }

    if (pRes->m_nDemands > 1) {
        return pRes->m_nDemands--;
    }
    if (pRes->m_nDemands <= 0) {
        return -1;
    }

    if ((pRes->m_nID & 0xc0000000) == 0x40000000) {
        (*pKeyEntry->m_ppPackedFiles)->ReleaseReference();
    }

    pRes->m_nDemands = 0;
    if (pRes->m_bInFreeList) {
        FreeResourceData(pRes, 0);
        pRes->m_bInFreeList = 0;
        if (pKeyEntry && pKeyEntry->m_bCanUnload && pKeyEntry->m_nOpenCount <= 0 && (*pKeyEntry->m_ppPackedFiles)->m_nAsyncRefCount <= 0) {
            UnloadKeyTable(&pKeyEntry->m_sName);
        }
    } else {
        m_lToBeFreed.AddTail(pRes);
        pRes->m_bInFreeList = 1;
        if (pKeyEntry && pKeyEntry->m_bCanUnload && pKeyEntry->m_nOpenCount <= 0 && (*pKeyEntry->m_ppPackedFiles)->m_nAsyncRefCount <= 0) {
            UnloadKeyTable(&pKeyEntry->m_sName);
        }
    }

    return 0;
}
