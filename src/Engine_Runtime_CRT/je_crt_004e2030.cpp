// Function: je_crt_004e2030
// Address:  0x004e2030 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:43:21.022Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e2030
/*
 * Notes:
 * CNWSObjectRecord::CNWSObjectRecord (0x004e2030, 19 bytes) default-constructs a 20-byte gameplay state record by zero-initializing all five 32-bit fields (+0x00 through +0x10).
 * 
 * Parameters & Key Fields:
 * - this (CNWSObjectRecord*): 0x14-byte record containing five 32-bit integer/pointer fields at offsets +0x00, +0x04, +0x08, +0x0c, and +0x10.
 * 
 * Algorithm & Side Effects:
 * 1. Preserves this in eax, sets ecx = 0, and writes 0 to offsets +0x04, +0x08, +0x0c, +0x00, and +0x10 in sequence.
 * 2. Returns this in eax.
 * 
 * Compiler & Codegen Notes:
 * - Leaf __thiscall constructor with zero stack frame and no callee-saved registers; reuses ecx=0 across all five dword stores.
 */

#include "je_common.h"

class CNWSObjectRecord {
public:
    int m_nField00;
    int m_nField04;
    int m_nField08;
    int m_nField0C;
    int m_nField10;

    CNWSObjectRecord();
};

CNWSObjectRecord::CNWSObjectRecord() {
    m_nField04 = 0;
    m_nField08 = 0;
    m_nField0C = 0;
    m_nField00 = 0;
    m_nField10 = 0;
}
