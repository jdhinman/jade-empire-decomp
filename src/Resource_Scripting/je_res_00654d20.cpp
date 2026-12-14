// Function: je_res_00654d20
// Address:  0x00654d20 (18 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:43:19.192Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00654d20
/*
 * Notes:
 * CResRefEmpty::CResRefEmpty (0x00654d20, 18 bytes) default-constructs a 16-byte Aurora resource reference (CResRef) by zero-initializing all 16 bytes of its internal character buffer.
 * 
 * Parameters & Key Fields:
 * - this (CResRefEmpty*): 16-byte resource reference object containing m_szResRef[16] at offset +0x00.
 * 
 * Algorithm & Side Effects:
 * 1. Preserves this in eax (constructor return value) and zeroes all four 32-bit dwords (+0x00, +0x04, +0x08, +0x0c) using ecx=0.
 * 2. Returns this in eax.
 * 
 * Compiler & Codegen Notes:
 * - Intrinsic memset(m_szResRef, 0, 16) expands inline into four 32-bit zero stores via edx=this, ecx=0 with zero stack frame and no external calls.
 */

#include "je_common.h"
#include <string.h>

class CResRefEmpty {
public:
    char m_szResRef[16];

    CResRefEmpty();
};

CResRefEmpty::CResRefEmpty() {
    memset(m_szResRef, 0, 16);
}
