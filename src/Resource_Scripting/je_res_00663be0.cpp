// Function: je_res_00663be0
// Address:  0x00663be0 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:40:20.507Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00663be0
/*
 * Notes:
 * CScriptResourceFilter::MatchesCurrentEntry is a __thiscall string-matching helper in Resource_Scripting.cpp (69 bytes, VA 0x00663be0, taking int bRequireEntry with ret 0x4). It validates whether the currently selected entry in a resource string table matches an inline filter name case-insensitively.
 * 
 * Struct layout and parameters:
 * - m_ppEntries (+0x23c): const char** array backing the resource entry list.
 * - m_nEntryCount (+0x240): int32_t number of valid entries in m_ppEntries.
 * - m_nCurrentIndex (+0x248): int32_t active selection index into m_ppEntries.
 * - m_szFilterName (+0x24c): embedded null-terminated char buffer holding the target comparison name.
 * - bRequireEntry (stack arg +0x4): controls fallback behavior when no valid entry string exists (returns 1 if bRequireEntry == 0, else 0).
 * 
 * Execution flow:
 * - Checks `m_nCurrentIndex >= 0 && m_nEntryCount > m_nCurrentIndex` and fetches `pEntry = m_ppEntries[m_nCurrentIndex]`.
 * - If the index is out of range or `pEntry` is null, returns `bRequireEntry == 0` via `xor eax, eax; cmp [esp+0x4], eax; sete al`.
 * - Otherwise calls CRT `_stricmp(pEntry, m_szFilterName)` (0x006b56cc) and converts zero equality to 1/0 via `neg eax; sbb eax, eax; add eax, 1`.
 * 
 * MSVC 7.1 (/O2 /G7) codegen: Writing `m_nEntryCount > m_nCurrentIndex` emits `cmp DWORD PTR [ecx+0x240], eax; jle`, and placing the null-entry early return before `_stricmp` matches the exact basic-block layout.
 */

#include "je_common.h"

extern "C" int __cdecl _stricmp(const char* s1, const char* s2);

class CScriptResourceFilter {
public:
    uint8_t m_pad00[0x23c];
    const char** m_ppEntries;
    int32_t m_nEntryCount;
    int32_t m_nAllocatedCount;
    int32_t m_nCurrentIndex;
    char m_szFilterName[64];

    int MatchesCurrentEntry(int bRequireEntry);
};

int CScriptResourceFilter::MatchesCurrentEntry(int bRequireEntry) {
    const char* pEntry = 0;
    if (m_nCurrentIndex >= 0 && m_nEntryCount > m_nCurrentIndex) {
        pEntry = m_ppEntries[m_nCurrentIndex];
    }

    if (!pEntry) {
        return bRequireEntry == 0;
    }

    return _stricmp(pEntry, m_szFilterName) == 0;
}
