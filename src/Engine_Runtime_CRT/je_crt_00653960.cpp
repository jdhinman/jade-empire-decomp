// Function: je_crt_00653960
// Address:  0x00653960 (113 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:34:50.333Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00653960
/*
 * Notes:
 * Subsystem: Aurora Engine String Class (`CExoString::operator!=`, Engine_Runtime_CRT.cpp).
 * Role: Performs null-safe inequality comparison between two `CExoString` objects, treating a null buffer pointer as equivalent to an empty `""` string, and returns `1` if the strings differ or `0` if they are equal.
 * 
 * Parameters & Struct Layout:
 * - `this` (`const CExoString*` in `ecx`): `+0x00` = `char* m_sString`, `+0x04` = `unsigned int m_nBufferLength`.
 * - `rhs` (`const CExoString&`, `[esp+0x4]`): right-hand string reference (`ret 0x4`).
 * 
 * Algorithm & Compiler Codegen Details:
 * When both `m_sString` and `rhs.m_sString` are non-null, executes `strcmp(m_sString, rhs.m_sString) != 0`, which MSVC 7.1 `/Oi` expands into its 2-byte-unrolled inline `strcmp` loop followed by `sbb eax, eax; sbb eax, -1` and `setne cl; mov eax, ecx`. When either pointer is null, checks whether the non-null string (if any) has a non-null first character (`m_sString[0] != '\0'` or `rhs.m_sString[0] != '\0'`): if so returns `1` (non-empty vs empty), otherwise returns `0` (both empty/null). Modders manipulating `CExoString` objects in native hooks can safely leave empty strings with `m_sString == NULL`, as `operator!=` normalizes `NULL` and `""` to equal.
 */

#include <string.h>

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    int operator!=(const CExoString& rhs) const;
};

int CExoString::operator!=(const CExoString& rhs) const {
    if (m_sString != 0 && rhs.m_sString != 0) {
        return strcmp(m_sString, rhs.m_sString) != 0;
    }
    if ((m_sString != 0 && m_sString[0] != '\0') ||
        (rhs.m_sString != 0 && rhs.m_sString[0] != '\0')) {
        return 1;
    }
    return 0;
}
