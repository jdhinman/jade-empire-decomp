// Function: je_crt_00653bb0
// Address:  0x00653bb0 (114 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T17:14:59.167Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00653bb0
/*
 * Notes:
 * Role/Subsystem:
 * Part of BioWare's core string class (`CExoString::operator>=(const CExoString&) const` in `Engine_Runtime_CRT.cpp`). Performs lexicographical greater-than-or-equal comparison between two `CExoString` instances while treating null string buffers as empty strings `""`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `const CExoString*` in `ecx`; `rOther` (`const CExoString&`) on stack (`ret 0x4`).
 * - `+0x00` (`m_sString`, `char*`): heap-allocated null-terminated character buffer, or `NULL` when empty.
 * - `+0x04` (`m_nBufferLength`, `unsigned int`): buffer capacity (not read).
 * 
 * Algorithm & Side Effects:
 * 1. If both `m_sString` and `rOther.m_sString` are non-null, compares them via `strcmp(m_sString, rOther.m_sString) >= 0` and returns `1` or `0`.
 * 2. If `m_sString` is null and `rOther.m_sString` is null or empty (`rOther.m_sString[0] == '\0'`), returns `1` (`"" >= ""`).
 * 3. If `m_sString` is non-null (so `rOther.m_sString` must be null), returns `1` (any string is `>= ""`).
 * 4. Otherwise (`m_sString` is null and `rOther` is non-empty), returns `0`.
 * 
 * Modding & Codegen Notes:
 * Used by sorted string tables, UI list ordering, and script string comparisons. MSVC 7.1 `/Oi` inlines `strcmp` as a 2-byte-unrolled comparison loop ending in `setge cl`, and in the null fallback reuses `eax == 0` directly on the return-0 path without emitting `xor eax, eax`.
 */

#include <string.h>

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    int operator>=(const CExoString& rOther) const;
};

int CExoString::operator>=(const CExoString& rOther) const {
    if (m_sString && rOther.m_sString) {
        return strcmp(m_sString, rOther.m_sString) >= 0;
    }
    if (!m_sString) {
        if (!rOther.m_sString || rOther.m_sString[0] == '\0') {
            return 1;
        }
    }
    if (!m_sString) {
        return 0;
    }
    return 1;
}
