// Function: je_res_006559c0
// Address:  0x006559c0 (66 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:10:46.794Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006559c0
/*
 * Notes:
 * Subsystem: Resource Manager (Resource_Scripting.cpp / CExoResMan).
 * Role: CExoResMan::GetResObject looks up a resource key table entry by CResRef and resource type, increments the attached CRes object's reference count if already loaded, and returns the CRes* pointer (or NULL if the resource is not found or has no loaded CRes).
 * 
 * Parameters & Struct Layout (__thiscall, ret 0x8):
 * - this (ECX): CExoResMan
 * - cResRef (const CResRef&): 16-byte resource reference name.
 * - nType (uint32_t / ResType): numeric resource type identifier.
 * - CKeyTableEntry: +0x00 m_cResRef (CResRef, 16 bytes), +0x10 m_pRes (CRes*).
 * - CRes: +0x1C m_nRefCount (int) — reference counter incremented on each lookup hit.
 * 
 * Algorithm & Codegen:
 * Declares local CExoKeyTable* pKeyTable (uninitialized, coalesced by MSVC 7.1 into the dead nType argument slot at [esp+0x10]) and CKeyTableEntry* pKeyEntry = 0, then invokes same-TU CExoResMan::GetKeyEntry (0x00655910). Because GetKeyEntry is defined in the same translation unit and does not escape &pKeyEntry, MSVC 7.1 (/O2 /G7) proves that incrementing m_pRes->m_nRefCount (+0x1C) cannot alias pKeyEntry on the stack, keeps pKeyEntry in ECX without reloading [esp], and emits add DWORD PTR [eax+0x1C], 1 before returning pKeyEntry->m_pRes.
 */

#include "je_common.h"

class CRes {
public:
    uint8_t m_aPad[0x1C];
    int m_nRefCount;
};

class CKeyTableEntry {
public:
    CResRef m_cResRef;
    CRes* m_pRes;
};

class CExoKeyTable;

class CExoResMan {
public:
    __declspec(noinline) int GetKeyEntry(const CResRef& cResRef, uint32_t nType, CExoKeyTable** ppKeyTable, CKeyTableEntry** ppKeyEntry);
    CRes* GetResObject(const CResRef& cResRef, uint32_t nType);
};

__declspec(noinline) int CExoResMan::GetKeyEntry(const CResRef& cResRef, uint32_t nType, CExoKeyTable** ppKeyTable, CKeyTableEntry** ppKeyEntry) {
    *ppKeyTable = 0;
    *ppKeyEntry = 0;
    return 0;
}

CRes* CExoResMan::GetResObject(const CResRef& cResRef, uint32_t nType) {
    CExoKeyTable* pKeyTable;
    CKeyTableEntry* pKeyEntry = 0;
    if (GetKeyEntry(cResRef, nType, &pKeyTable, &pKeyEntry)) {
        if (pKeyEntry->m_pRes != 0) {
            pKeyEntry->m_pRes->m_nRefCount++;
        }
        return pKeyEntry->m_pRes;
    }
    return 0;
}
