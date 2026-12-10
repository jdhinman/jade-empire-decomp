// Function: je_crt_006539e0
// Address:  0x006539e0 (114 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T17:11:48.305Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006539e0
/*
 * Notes:
 * Role/Subsystem:
 * Part of BioWare's core string class (`CExoString::operator!=(const char*) const` in `Engine_Runtime_CRT.cpp`). Compares a `CExoString` instance for inequality against a raw C-string pointer, treating null pointers as equivalent to the empty string `""`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `const CExoString*` in `ecx`; `szOther` (`const char*`) on stack (`ret 0x4`).
 * - `+0x00` (`m_sString`, `char*`): heap-allocated null-terminated string buffer, or `NULL` for an unallocated empty string.
 * - `+0x04` (`m_nBufferLength`, `unsigned int`): allocated buffer length (unused here).
 * 
 * Algorithm & Side Effects:
 * 1. If both `m_sString` and `szOther` are non-null, executes `strcmp(m_sString, szOther) != 0` and returns `1` or `0`.
 * 2. If `m_sString` is null, returns `0` when `szOther` is null or empty (`szOther[0] == '\0'`), and `1` otherwise.
 * 3. If `szOther` is null (while `m_sString` is non-null), returns `0` when `m_sString[0] == '\0'` and `1` otherwise.
 * 4. Pure read-only comparison with no side effects.
 * 
 * Modding & Codegen Notes:
 * Null-safe empty-string normalization prevents crashes when comparing uninitialized `CExoString` fields against string literals or `NULL`. With `/Oi` enabled, MSVC 7.1 inlines `strcmp` as an unrolled two-byte-per-iteration loop (`mov dl, [eax]; cmp dl, [esi]; ...; add eax, 2; add esi, 2`) with `sbb` sign folding and `setne cl`.
 */

#include <string.h>

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    int operator!=(const char* szOther) const;
};

int CExoString::operator!=(const char* szOther) const {
    if (m_sString && szOther) {
        return strcmp(m_sString, szOther) != 0;
    }
    if (m_sString) {
        if (m_sString[0] == '\0') {
            return 0;
        }
    } else if (!szOther || szOther[0] == '\0') {
        return 0;
    }
    return 1;
}
