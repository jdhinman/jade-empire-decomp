// Function: je_crt_004784c0
// Address:  0x004784c0 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:41:23.933Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004784c0
/*
 * Notes:
 * Role & Subsystem: Default constructor for a 28-byte BioWare Aurora runtime/combat trigger state record (modeled as CCombatTriggerState in Engine_Runtime_CRT.cpp) that resets six 32-bit state fields to zero and initializes its trailing index sentinel to -1.
 * 
 * Struct Layout & Parameters:
 * - Calling convention: __thiscall (this in ECX, returns this in EAX, 0 stack arguments).
 * - +0x00..+0x17 (24 B): m_nField00..m_nField14 (six 32-bit DWORD fields) — zero-initialized.
 * - +0x18 (4 B): m_nActiveIndex (int) — initialized to -1 (0xFFFFFFFF).
 * 
 * Algorithm & Side Effects:
 * 1. Copies this from ECX into EAX for the constructor return value.
 * 2. Zeroes ECX and writes zero to offsets +0x00, +0x04, +0x08, +0x0C, +0x10, and +0x14.
 * 3. Writes 0xFFFFFFFF (-1) to offset +0x18 and returns this in EAX.
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Leaf constructor with zero stack allocation and zero callee-saved registers.
 * - MSVC 7.1 (/O2) shares ECX=0 across all six zero stores and emits an immediate DWORD store mov DWORD PTR [eax+0x18], 0xffffffff for the single -1 field.
 */

#include "je_common.h"

class CCombatTriggerState {
public:
    uint32_t m_nField00;
    uint32_t m_nField04;
    uint32_t m_nField08;
    uint32_t m_nField0C;
    uint32_t m_nField10;
    uint32_t m_nField14;
    int m_nActiveIndex;

    CCombatTriggerState();
};

CCombatTriggerState::CCombatTriggerState() {
    m_nField00 = 0;
    m_nField04 = 0;
    m_nField08 = 0;
    m_nField0C = 0;
    m_nField10 = 0;
    m_nField14 = 0;
    m_nActiveIndex = -1;
}
