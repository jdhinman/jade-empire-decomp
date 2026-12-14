// Function: je_crt_00653860
// Address:  0x00653860 (125 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:02:11.727Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00653860
/*
 * Notes:
 * Subsystem & Role:
 * Aurora core string equality operator (`CExoString::operator==(const CExoString&) const`). Performs case-sensitive string comparison between two `CExoString` instances while treating `NULL` string buffers and empty (`""`) NUL-terminated buffers as equivalent.
 * 
 * Parameters & Key Struct Layout:
 * - `this` (`__thiscall` in `ecx`): left-hand `const CExoString*`.
 *   - `+0x00`: `char* m_sString` (heap buffer pointer, may be `NULL` for empty strings).
 *   - `+0x04`: `unsigned int m_nBufferLength` (unused here).
 * - `rhs` (`[esp+0x8]` after `push esi`): right-hand `const CExoString&` (`ret 0x4`).
 * 
 * Algorithm & Edge Cases:
 * 1. If both `m_sString` and `rhs.m_sString` are non-null, returns `strcmp(m_sString, rhs.m_sString) == 0`.
 * 2. Otherwise (at least one buffer is `NULL`):
 *    - Returns `1` if both buffers are `NULL`.
 *    - Returns `1` if `m_sString != NULL && m_sString[0] == '\0'`.
 *    - Returns `1` if `rhs.m_sString != NULL && rhs.m_sString[0] == '\0'`.
 *    - Returns `0` otherwise.
 * 
 * Compiler Codegen Details:
 * - MSVC `/Oi` expands `strcmp` inline into an unrolled 2-byte-per-iteration loop (`cmp dl, [esi]; jne; test cl, cl; je; cmp dl, [esi+1]; jne; add 2`) with `sbb/sbb -1` and `sete cl` conversion to 0/1 `int`.
 * - Separate `if` statements for the null/empty fallback cases reproduce the exact jump threading between `m_sString == NULL` and `rhs.m_sString == NULL`.
 */

#include <string.h>

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    int operator==(const CExoString& rhs) const;
};

int CExoString::operator==(const CExoString& rhs) const {
    if (m_sString != 0 && rhs.m_sString != 0) {
        return strcmp(m_sString, rhs.m_sString) == 0;
    }
    if (m_sString == 0 && rhs.m_sString == 0) {
        return 1;
    }
    if (m_sString != 0 && m_sString[0] == '\0') {
        return 1;
    }
    if (rhs.m_sString != 0 && rhs.m_sString[0] == '\0') {
        return 1;
    }
    return 0;
}
