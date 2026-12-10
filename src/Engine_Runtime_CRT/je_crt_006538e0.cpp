// Function: je_crt_006538e0
// Address:  0x006538e0 (118 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:18:20.615Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006538e0
/*
 * Notes:
 * Role/Subsystem:
 * Part of BioWare's core string class (`CExoString::operator==(const char*) const` in `Engine_Runtime_CRT.cpp`). Tests equality between a `CExoString` instance and a raw C-string pointer, treating null pointers as equal to empty strings `""`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `const CExoString*` in `ecx`; `szOther` (`const char*`) on stack (`ret 0x4`).
 * - `+0x00` (`m_sString`, `char*`): heap-allocated null-terminated string buffer, or `NULL` when empty.
 * - `+0x04` (`m_nBufferLength`, `unsigned int`): buffer length (unused here).
 * 
 * Algorithm & Side Effects:
 * 1. If both `m_sString` and `szOther` are non-null, executes `strcmp(m_sString, szOther) == 0` and returns `1` or `0`.
 * 2. If both pointers are null, returns `1`.
 * 3. If `m_sString` is non-null and `m_sString[0] == '\0'`, returns `1`.
 * 4. If `szOther` is non-null and `szOther[0] == '\0'`, returns `1`.
 * 5. Otherwise returns `0`. Pure read-only comparison with no side effects.
 * 
 * Modding & Codegen Notes:
 * Pairs directly with `CExoString::operator!=(const char*)` (`0x6539e0`). With `/Oi` enabled, MSVC 7.1 inlines `strcmp` as a two-byte-per-iteration loop ending with `sbb` sign folding and `sete cl`, and structures the four null/empty checks cleanly in sequence.
 */

#include <string.h>

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    int operator==(const char* szOther) const;
};

int CExoString::operator==(const char* szOther) const {
    if (m_sString && szOther) {
        return strcmp(m_sString, szOther) == 0;
    }
    if (!m_sString && !szOther) {
        return 1;
    }
    if (m_sString && m_sString[0] == '\0') {
        return 1;
    }
    if (szOther && szOther[0] == '\0') {
        return 1;
    }
    return 0;
}
