// Function: je_crt_00653b40
// Address:  0x00653b40 (101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:39:21.302Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00653b40
/*
 * Notes:
 * CExoStr::operator>(const char*) (VA 0x00653b40, 101 bytes, Engine_Runtime_CRT.cpp) implements lexicographical greater-than comparison between a BioWare Aurora `CExoString` and a C-style string pointer, treating null pointers as equivalent to empty strings.
 * 
 * Parameters & Layout:
 * - `this` (ECX): `CExoString` instance (`m_sString` at +0x00, `m_nBufferLength` at +0x04).
 * - `szOther` (stack +0x04, ESI, `ret 0x4`): Null-terminated ASCII C-string to compare against (may be null).
 * 
 * Algorithm & Side Effects:
 * 1. If `m_sString` is null, jumps directly to the shared `return 0` epilogue.
 * 2. If `szOther` is non-null, runs MSVC's `/Oi` inlined 2-byte-unrolled `strcmp(m_sString, szOther)` loop and returns `(result > 0)` via `test eax, eax; setg cl; mov eax, ecx`.
 * 3. If `szOther` is null, checks `m_sString[0] != '\0'`, returning `1` if non-empty and falling through to `return 0` otherwise.
 * 
 * Modding & Codegen Notes:
 * Nesting `if (m_sString) { if (szOther) return strcmp(...) > 0; if (m_sString[0] != '\0') return 1; } return 0;` reproduces MSVC 7.1's exact fallthrough `strcmp` layout and shared `return 0` tail. Twin of `CExoString::operator>(const CExoString&)` at 0x00653ad0.
 */

#include "je_common.h"
#include <string.h>

class CExoStr {
public:
    char* m_sString;
    uint32_t m_nBufferLength;

    int operator>(const char* szOther) const;
};

int CExoStr::operator>(const char* szOther) const {
    if (m_sString) {
        if (szOther) {
            return strcmp(m_sString, szOther) > 0;
        }
        if (m_sString[0] != '\0') {
            return 1;
        }
    }
    return 0;
}
