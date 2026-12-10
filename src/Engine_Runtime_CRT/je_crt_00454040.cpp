// Function: je_crt_00454040
// Address:  0x00454040 (110 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:21:00.594Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00454040
/*
 * Notes:
 * CNamedEntryFinder::FindByPrefix (VA 0x00454040, 110 bytes, Engine_Runtime_CRT.cpp) searches a container's entry array for the first object whose virtual `GetName()` string starts with a specified prefix.
 * 
 * Parameters & Layout:
 * - `this` (ECX, unused): Finder/controller instance (`ret 0x8`).
 * - `pContainer` (stack +0x04, EDI): Container holding `m_pEntries` (`CNamedEntry**`) at +0x170 and `m_nNumEntries` (`int`) at +0x174.
 * - `szPrefix` (stack +0x08): Null-terminated ASCII prefix string.
 * - `CNamedEntry::GetName()` (vtable +0x04): Virtual method returning `const char*` name of the entry.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `pFound = 0`, `bFound = false`, `i = 0`, and computes `nPrefixLen = strlen(szPrefix)` via MSVC's inlined `/Oi` byte-scan loop, spilling `nPrefixLen` to `[esp+0x10]`.
 * 2. Loops `while (!bFound && i < pContainer->m_nNumEntries)`: fetches `pContainer->m_pEntries[i]->GetName()` and compares against `szPrefix` for `nPrefixLen` bytes via `strncmp` (0x6b2c80).
 * 3. On match (`== 0`), records `pFound = pContainer->m_pEntries[i]` and sets `bFound = true`.
 * 4. Returns `pFound` (or `NULL` if no entry matched).
 * 
 * Modding & Codegen Notes:
 * Placing `!bFound` first in `while (!bFound && i < pContainer->m_nNumEntries)` lets MSVC 7.1 peel the entry `!bFound` test (known true) and place `cmp esi, [edi+0x174]` at loop top with `test bl, bl; je` at the backedge.
 */

#include "je_common.h"
#include <string.h>

class CNamedEntry {
public:
    virtual ~CNamedEntry();
    virtual const char* GetName() const = 0;
};

class CNamedEntryContainer {
public:
    unsigned char m_pad00[0x170];
    CNamedEntry** m_pEntries;
    int m_nNumEntries;
};

class CNamedEntryFinder {
public:
    CNamedEntry* FindByPrefix(CNamedEntryContainer* pContainer, const char* szPrefix);
};

CNamedEntry* CNamedEntryFinder::FindByPrefix(CNamedEntryContainer* pContainer, const char* szPrefix) {
    CNamedEntry* pFound = 0;
    bool bFound = false;
    int i = 0;
    size_t nPrefixLen = strlen(szPrefix);
    while (!bFound && i < pContainer->m_nNumEntries) {
        if (strncmp(pContainer->m_pEntries[i]->GetName(), szPrefix, nPrefixLen) == 0) {
            pFound = pContainer->m_pEntries[i];
            bFound = true;
        }
        i++;
    }
    return pFound;
}
