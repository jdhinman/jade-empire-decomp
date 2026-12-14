// Function: je_res_00656c20
// Address:  0x00656c20 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:21:35.377Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00656c20
/*
 * Notes:
 * Subsystem & Role:
 * BioWare Aurora Engine 16-byte resource reference inequality operator CResRef::operator!= in Resource_Scripting.cpp. Compares the 16-byte m_resRef buffers of two CResRef instances and returns 1 if they differ or 0 if they are identical.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): const CResRef* containing char m_resRef[16] at +0x00.
 * - rhs ([esp+0x08] after save): const CResRef& right-hand operand.
 * 
 * Algorithm & Side Effects:
 * 1. Compares 4 dwords (16 bytes) via repz cmpsd between rhs.m_resRef (ESI) and this->m_resRef (EDI).
 * 2. Converts the non-zero flag into AL via setne al with EAX pre-zeroed, returning 1 on mismatch or 0 on match (ret 0x4).
 * 
 * Compiler Codegen Notes:
 * With /Oi enabled, MSVC 7.1 inlines memcmp(rhs.m_resRef, m_resRef, 16) != 0 into mov ecx, 4; repz cmpsd; setne al, matching all 11 instructions cleanly.
 */

#include <string.h>

class CResRef {
public:
    char m_resRef[16];
    int operator!=(const CResRef& rhs) const;
};

int CResRef::operator!=(const CResRef& rhs) const {
    return memcmp(rhs.m_resRef, m_resRef, 16) != 0;
}
