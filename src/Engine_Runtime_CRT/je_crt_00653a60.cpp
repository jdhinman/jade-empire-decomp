// Function: je_crt_00653a60
// Address:  0x00653a60 (112 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:58:11.320Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00653a60
/*
 * Notes:
 * Subsystem: Core Aurora string library (Engine_Runtime_CRT / CExoString).
 * Role: CExoString::operator<(const CExoString& rhs) const performs a null-safe lexicographical less-than comparison between two CExoString instances, used by sorted containers, resource lookup maps, and UI string sorting.
 * Parameters and struct layout:
 * - this (ecx): left-hand CExoString instance. Field m_sString (+0x00) is a nullable NUL-terminated char pointer; m_nBufferLength (+0x04) stores the allocated buffer size.
 * - rhs ([esp+0x04]): const reference to the right-hand CExoString.
 * Algorithm and edge cases:
 * If this->m_sString is non-null: when rhs.m_sString is also non-null, it evaluates strcmp(m_sString, rhs.m_sString) < 0 and returns 1 or 0; if rhs.m_sString is null, it returns 0 because a non-null string is never strictly less than an empty/null string. If this->m_sString is null: it treats null as the empty string and returns 1 only if rhs.m_sString is non-null and its first character is non-NUL (rhs.m_sString[0] != '\0'), otherwise returning 0.
 * Modding hooks and codegen details:
 * This null-tolerant semantics ensures empty and unallocated CExoStrings compare identically in binary searches and map keys. MSVC 7.1 (/O2 /Oi) emits an inline 2-byte-unrolled strcmp loop with sbb/setl comparison and separate null-pointer fast paths without allocating any stack frame.
 */

#include "je_common.h"
#include <string.h>

class CExoManagedString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    int operator<(const CExoManagedString& rhs) const;
};

int CExoManagedString::operator<(const CExoManagedString& rhs) const {
    if (m_sString != 0) {
        if (rhs.m_sString != 0) {
            return strcmp(m_sString, rhs.m_sString) < 0;
        }
    } else {
        if (rhs.m_sString != 0 && rhs.m_sString[0] != 0) {
            return 1;
        }
    }
    return 0;
}
