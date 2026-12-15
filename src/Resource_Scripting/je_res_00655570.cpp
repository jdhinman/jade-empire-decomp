// Function: je_res_00655570
// Address:  0x00655570 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:47:17.437Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00655570
/*
 * Notes:
 * CExoResourceCache::AcquireEntry (Resource_Scripting.cpp, VA 0x00655570) is a `__thiscall` resource-acquisition method (1 stack arg, `ret 0x4`, returning `int` boolean) that looks up a cached resource entry, activates its underlying resource object, and updates reference tracking counters.
 * 
 * Layout and parameters:
 * - `this` (ECX): `CExoResourceCache` instance with an active-resource counter `m_nActiveCount` at offset `+0x7C`.
 * - `pKey` (void*, `[esp+4]`): lookup key forwarded to `FindEntry` (VA 0x00655510).
 * - `CExoResourceEntry`: holds a pointer `m_pSlot` at `+0x4C` to a `CExoResourceSlot` whose `+0x00` field is `CExoResource* m_pResource`.
 * - `CExoResource`: polymorphic resource with virtual `Acquire()` at vtable slot 1 (`+0x04`) and reference count `m_nRefCount` at `+0x28`.
 * 
 * Algorithm and side effects: calls `FindEntry(pKey)`; if null, returns 0. Otherwise invokes `pEntry->m_pSlot->m_pResource->Acquire()` via vtable slot 1, reloads `m_pResource`, increments `m_nRefCount` (+0x28), and if `m_nRefCount` transitioned from 0 to 1, increments `this->m_nActiveCount` (+0x7C). Returns 1 on success.
 * 
 * Edge cases and invariants: reloading `m_pSlot->m_pResource` after the virtual call respects potential mutation during `Acquire()`, and `m_nActiveCount` is only bumped on the initial 0-to-1 reference transition.
 * 
 * Compiler codegen notes (MSVC 7.1 /O2 /G7): `eax` is loaded once with `1` and reused for `add [ecx+0x28], eax`, `cmp [ecx+0x28], eax`, `add [edi+0x7c], eax`, and the return value, with `add ..., eax` preferred over `inc` under `/G7`.
 */

#include "je_common.h"

class CExoResource {
public:
    unsigned char m_pad04[0x24];
    int m_nRefCount;

    virtual ~CExoResource();
    virtual void Acquire();
};

class CExoResourceSlot {
public:
    CExoResource* m_pResource;
};

class CExoResourceEntry {
public:
    unsigned char m_pad00[0x4C];
    CExoResourceSlot* m_pSlot;
};

class CExoResourceCache {
public:
    unsigned char m_pad00[0x7C];
    int m_nActiveCount;

    CExoResourceEntry* FindEntry(void* pKey);
    int AcquireEntry(void* pKey);
};

int CExoResourceCache::AcquireEntry(void* pKey) {
    CExoResourceEntry* pEntry = FindEntry(pKey);
    if (pEntry != 0) {
        pEntry->m_pSlot->m_pResource->Acquire();
        CExoResource* pRes = pEntry->m_pSlot->m_pResource;
        pRes->m_nRefCount++;
        if (pRes->m_nRefCount == 1) {
            m_nActiveCount++;
        }
        return 1;
    }
    return 0;
}
