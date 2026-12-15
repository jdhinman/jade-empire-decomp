// Function: je_res_00656ba0
// Address:  0x00656ba0 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:07:00.644Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00656ba0
/*
 * Notes:
 * CScriptSymbolTable::CountMatchingEntries is a scripting/resource table query in Resource_Scripting.cpp that counts how many entries in a contiguous array of 12-byte symbol records have a name matching the provided string.
 * 
 * Signature & Layout:
 * - Calling convention: __thiscall (`this` in ECX, 1 stack parameter `const CScriptString& sName`, returns `int` in EAX, cleans 4 bytes via `ret 0x4`).
 * - `CScriptSymbolTable`: stores active element count `m_nCount` at `+0x00`, capacity at `+0x04`, and element buffer pointer `m_pEntries` at `+0x08`.
 * - `CScriptSymbolEntry`: 12-byte (`0x0C`) record beginning with an 8-byte `CScriptString` (`m_sName` at `+0x00`) followed by a 4-byte payload (`m_nValue` at `+0x08`).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes loop index `i = 0` (`edi`) and match counter `nMatches = 0` (`ebp`).
 * 2. If `m_nCount <= 0`, skips the loop and returns `0`.
 * 3. Otherwise iterates `i` from `0` to `m_nCount - 1`, advancing a byte-offset induction variable (`ebx`) by `0x0C` per iteration, reloading `m_pEntries` from `[esi+0x8]`, and invoking `CScriptString::operator==` (`int` return) on `&m_pEntries[i].m_sName` against `sName`.
 * 4. Increments `nMatches` whenever the string comparison returns non-zero, and returns `nMatches` in `eax`.
 * 
 * Edge Cases & Codegen:
 * - Read-only traversal with no heap allocations or mutations; safely handles `m_nCount <= 0` without dereferencing `m_pEntries`.
 * - Compiled with MSVC 7.1 `/O2 /G7`, which emits `add ebp, 1` and `add edi, 1` instead of `inc` and strength-reduces the 12-byte array stride into `add ebx, 0xc`.
 */

#include "je_common.h"

struct CScriptString {
    char* m_sString;
    uint32_t m_nBufferLength;

    int operator==(const CScriptString& sOther) const;
};

struct CScriptSymbolEntry {
    CScriptString m_sName;
    uint32_t m_nValue;
};

struct CScriptSymbolTable {
    int m_nCount;
    int m_nCapacity;
    CScriptSymbolEntry* m_pEntries;

    int CountMatchingEntries(const CScriptString& sName);
};

int CScriptSymbolTable::CountMatchingEntries(const CScriptString& sName) {
    int nMatches = 0;
    for (int i = 0; i < m_nCount; ++i) {
        if (m_pEntries[i].m_sName == sName) {
            ++nMatches;
        }
    }
    return nMatches;
}
