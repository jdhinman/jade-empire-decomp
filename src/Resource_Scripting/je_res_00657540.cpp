// Function: je_res_00657540
// Address:  0x00657540 (58 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:11:39.190Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00657540
/*
 * Notes:
 * CExoResMan::Exists(const CResRef& cResRef, uint32_t nType, uint32_t* pTableType) checks whether a resource identified by `(cResRef, nType)` exists in any loaded key table managed by the Aurora Engine resource manager (Resource_Scripting.cpp), and optionally returns the owning key table's type flag.
 * 
 * Parameters and object layout:
 * - `this` (ECX): pointer to the `CExoResMan` instance, forwarded unchanged to `CExoResMan::GetKeyEntry`.
 * - `cResRef` (`[esp+0x4]`): reference to the 16-byte `CResRef` resource name.
 * - `nType` (`[esp+0x8]`): 32-bit resource type identifier.
 * - `pTableType` (`[esp+0xC]`): optional output pointer; if non-null and the resource is found, receives `pKeyTable->m_nTableType` from offset `0x28` of the matched `CExoKeyTable`.
 * 
 * Algorithm and side effects:
 * Initializes a local `CExoKeyTable* pKeyTable` to NULL, declares an uninitialized `CKeyTableEntry* pKeyEntry`, and calls `GetKeyEntry(cResRef, nType, &pKeyTable, &pKeyEntry)`. If `GetKeyEntry` returns non-zero (found) and `pTableType` is non-null, writes `pKeyTable->m_nTableType` (`[pKeyTable + 0x28]`) into `*pTableType`. Returns the integer result of `GetKeyEntry` in EAX without modifying `CExoResMan` state.
 * 
 * Compiler codegen notes:
 * Under MSVC .NET 2003 (/O2 /Oy), because `pKeyEntry` is uninitialized and never read after `GetKeyEntry` returns, the compiler eliminates a separate stack slot for it and aliases `&pKeyEntry` onto the dead `nType` parameter slot (`lea eax, [esp+0xc]`), reserving only 4 bytes (`push ecx`) for `pKeyTable`. Cleans 0x0C bytes of stack arguments (`ret 0xc`).
 */

#include "je_common.h"

struct CKeyTableEntry;

class CExoKeyTable {
public:
    uint8_t m_pad00[0x28];
    uint32_t m_nTableType;
};

class CExoResMan {
public:
    int GetKeyEntry(const CResRef& cResRef, uint32_t nType, CExoKeyTable** pKeyTable, CKeyTableEntry** pKeyEntry);
    int Exists(const CResRef& cResRef, uint32_t nType, uint32_t* pTableType);
};

int CExoResMan::Exists(const CResRef& cResRef, uint32_t nType, uint32_t* pTableType) {
    CExoKeyTable* pKeyTable = 0;
    CKeyTableEntry* pKeyEntry;
    int bExists = GetKeyEntry(cResRef, nType, &pKeyTable, &pKeyEntry);
    if (bExists != 0 && pTableType != 0) {
        *pTableType = pKeyTable->m_nTableType;
    }
    return bExists;
}
