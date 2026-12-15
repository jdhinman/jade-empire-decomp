// Function: je_res_00655020
// Address:  0x00655020 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:33:07.046Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00655020
/*
 * Notes:
 * CResRef::operator=(const CResRef& rhs) (Resource_Scripting.cpp) assigns one 16-byte BioWare Aurora resource reference (CResRef) to another and returns a copy of *this by value.
 * 
 * Parameters and struct layout:
 * - Uses __thiscall (this pointer in ECX, two 32-bit stack arguments cleaned via ret 0x8).
 * - Hidden sret pointer (CResRef*) at [esp+4] on entry: caller-allocated 16-byte return slot returned in EAX.
 * - rhs (const CResRef&) at [esp+8] on entry: source 16-byte resource reference.
 * - CResRef::m_resRef (char[16]) occupies offsets +0x00 through +0x0F (no null terminator required when all 16 bytes are used).
 * 
 * Algorithm and side effects:
 * - Copies all 16 bytes from rhs.m_resRef into this->m_resRef.
 * - Copies all 16 bytes of *this into the hidden return-value slot pointed to by sret and returns sret in EAX.
 * - Unlike standard C++ assignment operators that return CResRef&, Aurora's CResRef::operator= returns CResRef by value, causing the second 16-byte copy at every non-inlined call site.
 * 
 * Edge cases and invariants:
 * - Self-assignment (this == &rhs) is safe because all 16 bytes are copied in-order without freeing or mutating external state.
 * - Does not normalize case or null-terminate the 16-byte buffer; raw bytes are preserved verbatim.
 * 
 * Compiler codegen details:
 * - Under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy), both the 16-byte memcpy intrinsic and the 16-byte struct return copy are unrolled into four 32-bit dword moves using ESI as the temporary transfer register.
 */

#include <string.h>

class CResRef {
public:
    char m_resRef[16];

    CResRef operator=(const CResRef& rhs);
};

CResRef CResRef::operator=(const CResRef& rhs) {
    memcpy(m_resRef, rhs.m_resRef, 16);
    return *this;
}
