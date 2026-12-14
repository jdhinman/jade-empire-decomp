// Function: je_crt_0045a420
// Address:  0x0045a420 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:40:54.473Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0045a420
/*
 * Notes:
 * Role & Subsystem:
 * Two-level lookup wrapper (`CRuntimeTableManager::FindNestedEntry`) in `Engine_Runtime_CRT.cpp` that resolves a top-level entry by name/key and then queries its nested sub-table (`m_pSubTable` at offset `0x10`) for a secondary key.
 * 
 * Parameters & Layout:
 * - `this` (`ECX`, `__thiscall`, callee cleans 8 bytes via `ret 0x8`): pointer to `CRuntimeTableManager`, forwarded untouched in `ECX` to `FindEntry`.
 * - `sName` (`[esp+0x4]`, `const char*`): primary lookup key passed to `FindEntry` (`0x00459CF0`).
 * - `sKey` (`[esp+0x8]`, `const char*`): secondary lookup key passed to `CRuntimeSubTable::FindSubEntry` (`0x00459E90`).
 * - `CRuntimeEntry + 0x10`: `m_pSubTable` (`CRuntimeSubTable*`), pointer to the child table whose internal array is scanned by `FindSubEntry`.
 * - Return (`EAX`, `void*`): pointer to the matching sub-entry, or `NULL` (`0`) if the primary lookup fails (or if the secondary lookup returns `NULL`).
 * 
 * Algorithm & Side Effects:
 * Calls `this->FindEntry(sName)` (`0x00459CF0`), which scans the manager's `CExoArrayList` at `this + 0x54`. If `FindEntry` returns a non-null `CRuntimeEntry*`, loads `pEntry->m_pSubTable` from `[eax + 0x10]` and returns `pEntry->m_pSubTable->FindSubEntry(sKey)` (`0x00459E90`, scanning `subTable + 0x48`). If `FindEntry` returns `NULL`, returns `0` immediately without dereferencing. Pure read-only query with no allocations or side effects.
 * 
 * Edge Cases & Invariants:
 * Safely guards against a missing top-level entry (`pEntry == NULL`), returning `0`. Assumes that any valid `CRuntimeEntry` returned by `FindEntry` holds a valid non-null `m_pSubTable` pointer at offset `0x10`.
 * 
 * Compiler Codegen Details:
 * Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), no callee-saved registers are touched. `this` remains in `ECX` for the first `__thiscall`, `test eax, eax; je` branches to `xor eax, eax; ret 0x8`, and the non-null path reloads `sKey` from `[esp+0x8]`, loads `ECX` from `[eax+0x10]`, calls `FindSubEntry`, and returns directly via `ret 0x8`.
 */

#include "je_common.h"

class CRuntimeSubTable {
public:
    void* FindSubEntry(const char* sKey);
};

struct CRuntimeEntry {
    unsigned char m_aHeader[0x10];
    CRuntimeSubTable* m_pSubTable;
};

class CRuntimeTableManager {
public:
    CRuntimeEntry* FindEntry(const char* sName);
    void* FindNestedEntry(const char* sName, const char* sKey);
};

void* CRuntimeTableManager::FindNestedEntry(const char* sName, const char* sKey) {
    CRuntimeEntry* pEntry = FindEntry(sName);
    if (pEntry) {
        return pEntry->m_pSubTable->FindSubEntry(sKey);
    }
    return 0;
}
