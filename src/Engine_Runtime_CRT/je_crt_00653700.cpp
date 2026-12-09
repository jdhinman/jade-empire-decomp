// Function: je_crt_00653700
// Address:  0x00653700 (174 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:04:07.577Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00653700
/*
 * Notes:
 * CAuroraString::operator= (`CExoString::operator=`) performs deep copy assignment from another `CExoString`, reusing the existing heap buffer when it is already large enough and releasing it when assigning an empty string.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CExoString`: `char* m_sString` at `+0x0` and `unsigned int m_nBufferLength` at `+0x4`.
 * - Stack argument (`__thiscall`, `ret 0x4`): `const CAuroraString& rhs`.
 * 
 * Algorithm & Side Effects:
 * - Guards against self-assignment (`if (this != &rhs)`).
 * - Measures `nLength = (rhs.m_sString != 0) ? strlen(rhs.m_sString) : 0`.
 * - If `m_sString != 0` and either `nLength == 0` or `nLength + 1 > m_nBufferLength`, releases `m_sString` via `delete[]` and zeroes both `m_nBufferLength` and `m_sString`.
 * - If `nLength > 0`: allocates `new char[nLength + 1]` (storing `m_nBufferLength = nLength + 1`) when `m_sString == 0`, then copies `rhs.m_sString` via `strcpy`. Otherwise, if `m_sString != 0`, frees it and zeroes both fields.
 * - Returns `*this` in `EAX`.
 * 
 * Compiler Codegen:
 * - Under `/O2 /Oi`, MSVC 7.1 inlines both `strlen` (byte-scan loop `mov cl,[eax]; add eax,1; test cl,cl; jne`) and `strcpy` (`mov al,[ecx]; mov [edx],al; ...`), matching all 68 instructions verbatim.
 */

#include "je_common.h"
#include <string.h>

class CAuroraString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    CAuroraString& operator=(const CAuroraString& rhs);
};

CAuroraString& CAuroraString::operator=(const CAuroraString& rhs) {
    if (this != &rhs) {
        unsigned int nLength = 0;
        if (rhs.m_sString != 0) {
            nLength = (unsigned int)strlen(rhs.m_sString);
        }

        if (m_sString != 0) {
            if (nLength == 0 || nLength + 1 > m_nBufferLength) {
                delete[] m_sString;
                m_nBufferLength = 0;
                m_sString = 0;
            }
        }

        if (nLength > 0) {
            if (m_sString == 0) {
                m_nBufferLength = nLength + 1;
                m_sString = new char[m_nBufferLength];
            }
            strcpy(m_sString, rhs.m_sString);
        } else {
            if (m_sString != 0) {
                delete[] m_sString;
                m_sString = 0;
                m_nBufferLength = 0;
            }
        }
    }
    return *this;
}
