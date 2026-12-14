// Function: je_crt_00653ef0
// Address:  0x00653ef0 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:19:58.259Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00653ef0
/*
 * Notes:
 * CExoStringParser::AsFloat (0x00653ef0, Engine_Runtime_CRT.cpp) parses a BioWare CExoString's null-terminated character buffer into a single-precision floating-point value via the CRT atof routine, safely returning 0.0f when the string buffer pointer is NULL.
 * 
 * Parameters and Calling Convention:
 * - __thiscall on const CExoString* (ECX); takes no stack arguments and returns float on the x87 FPU top-of-stack register ST(0).
 * 
 * Struct Offsets and Algorithm:
 * 1. Loads m_sString (const char* at +0x0) into EAX and tests for NULL.
 * 2. When non-NULL, pushes m_sString, calls CRT atof (0x006b2f83), cleans the 4-byte __cdecl argument with add esp, 0x4, and returns the converted value directly on ST(0).
 * 3. When NULL, loads the 32-bit float constant 0.0f from 0x006e1848 onto ST(0) and returns.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 (/O2 /Oy /Op-), the cast from atof's double return value to float does not force a stack round-trip truncation, allowing the return from atof to remain directly on ST(0) while the NULL branch loads 0.0f via fld DWORD PTR ds:<addr> (9 instructions, 23 bytes).
 */

#include "je_common.h"

extern "C" double __cdecl atof(const char* pStr);

class CExoStringParser {
public:
    const char* m_sString;
    uint32_t m_nBufferLength;

    float AsFloat() const;
};

float CExoStringParser::AsFloat() const {
    if (m_sString != 0) {
        return (float)atof(m_sString);
    }
    return 0.0f;
}
