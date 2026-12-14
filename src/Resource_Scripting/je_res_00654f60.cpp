// Function: je_res_00654f60
// Address:  0x00654f60 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:21:34.072Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00654f60
/*
 * Notes:
 * Subsystem & Role:
 * BioWare Aurora Engine 16-byte resource reference equality operator CResRef::operator== in Resource_Scripting.cpp. Compares the 16-byte m_resRef character buffers of two CResRef instances for exact equality, returning 1 if identical and 0 otherwise.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): const CResRef* containing char m_resRef[16] at +0x00.
 * - rhs ([esp+0x08] after save): const CResRef& right-hand operand.
 * 
 * Algorithm & Side Effects:
 * 1. Performs a 16-byte comparison (4 dwords via repz cmpsd) between rhs.m_resRef (ESI) and this->m_resRef (EDI).
 * 2. Materializes the zero flag into AL via sete al and returns a 32-bit int (0 or 1, with upper bytes cleared by xor eax, eax).
 * 
 * Compiler Codegen Notes:
 * With /Oi intrinsics enabled, MSVC 7.1 inlines memcmp(rhs.m_resRef, m_resRef, 16) == 0 into mov ecx, 4; repz cmpsd; sete al, matching all 11 instructions identically.
 */

#include <string.h>

class CResRef {
public:
    char m_resRef[16];
    int operator==(const CResRef& rhs) const;
};

int CResRef::operator==(const CResRef& rhs) const {
    return memcmp(rhs.m_resRef, m_resRef, 16) == 0;
}
