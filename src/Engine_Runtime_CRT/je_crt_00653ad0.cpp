// Function: je_crt_00653ad0
// Address:  0x00653ad0 (102 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:39:45.069Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00653ad0
/*
 * Notes:
 * CExoStr::operator>(const CExoStr&) (VA 0x00653ad0, 102 bytes, Engine_Runtime_CRT.cpp) implements lexicographical greater-than comparison between two BioWare Aurora `CExoString` objects, treating null internal buffers as equivalent to empty strings.
 * 
 * Parameters & Layout:
 * - `this` (ECX): Left-hand `CExoString` (`m_sString` at +0x00, `m_nBufferLength` at +0x04).
 * - `sOther` (stack +0x04, `const CExoString&`, `ret 0x4`): Right-hand `CExoString` whose `m_sString` pointer is dereferenced into ESI.
 * 
 * Algorithm & Side Effects:
 * 1. If `this->m_sString` is null, returns `0` immediately via the shared epilogue.
 * 2. Dereferences `sOther.m_sString`. If non-null, executes MSVC's `/Oi` inlined 2-byte-unrolled `strcmp(m_sString, sOther.m_sString)` loop and returns `(result > 0)`.
 * 3. If `sOther.m_sString` is null, checks `m_sString[0] != '\0'`, returning `1` when non-empty and `0` otherwise.
 * 
 * Modding & Codegen Notes:
 * Direct sibling of `CExoString::operator>(const char*)` (0x00653b40), differing only by the extra `mov esi, DWORD PTR [ecx]` dereference of `sOther.m_sString`. Used throughout Aurora resource maps and sorting predicates.
 */

#include "je_common.h"
#include <string.h>

class CExoStr {
public:
    char* m_sString;
    uint32_t m_nBufferLength;

    int operator>(const CExoStr& sOther) const;
};

int CExoStr::operator>(const CExoStr& sOther) const {
    if (m_sString) {
        if (sOther.m_sString) {
            return strcmp(m_sString, sOther.m_sString) > 0;
        }
        if (m_sString[0] != '\0') {
            return 1;
        }
    }
    return 0;
}
