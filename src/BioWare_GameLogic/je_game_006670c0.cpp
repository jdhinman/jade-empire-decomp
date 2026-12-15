// Function: je_game_006670c0
// Address:  0x006670c0 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:52:56.703Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006670c0
/*
 * Notes:
 * CInputMapper::CInputMapper() is a __thiscall constructor in BioWare_GameLogic.cpp (VA 0x006670c0, 70 B) that initializes an input-mapping / key-binding state object (called from 0x00667200).
 * 
 * Parameters & Key Offsets:
 * - this (ECX -> EBX, returned in EAX): CInputMapper* instance (total initialized span 0x618 bytes).
 * - this +0x000 .. +0x4B3: uint32_t m_aKeyStates[0x12D] (301 dwords = 0x4B4 bytes), zero-initialized via memset.
 * - this +0x4B4: int m_nActiveCount, initialized to 0.
 * - this +0x4B8 .. +0x567: int m_aPrimaryBindings[0x2C] (44 entries, 0xB0 bytes), initialized to -1 (0xFFFFFFFF).
 * - this +0x568 .. +0x617: int m_aDefaultBindings[0x2C] (44 entries, 0xB0 bytes), populated by calling GetDefaultKeyForAction(i) (0x0040a920) for i in 0..43.
 * 
 * Algorithm:
 * 1. Loops i from 0 to 0x2B (43 inclusive), setting m_aPrimaryBindings[i] = -1 and m_aDefaultBindings[i] = this->GetDefaultKeyForAction(i).
 * 2. Zeroes the 0x4B4-byte m_aKeyStates buffer with memset and sets m_nActiveCount = 0.
 * 3. Returns this in EAX per the C++ constructor ABI.
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /Oi /Oy /G7) maintains a single pointer induction variable EDI = &m_aDefaultBindings[i], addressing m_aPrimaryBindings[i] as [edi-0xB0], increments with `add esi, 1` (/G7), lowers memset to `rep stosd` (ecx = 0x12D), and reuses zeroed EAX to clear [ebx+0x4B4].
 */

#include "je_common.h"
#include <string.h>

class CInputMapper {
public:
    uint32_t m_aKeyStates[0x12D]; // +0x000 .. +0x4B3 (0x4B4 bytes)
    int m_nActiveCount;           // +0x4B4
    int m_aPrimaryBindings[0x2C]; // +0x4B8 .. +0x567
    int m_aDefaultBindings[0x2C]; // +0x568 .. +0x617

    int GetDefaultKeyForAction(int nAction);
    CInputMapper();
};

CInputMapper::CInputMapper() {
    for (int i = 0; i < 0x2C; ++i) {
        m_aPrimaryBindings[i] = -1;
        m_aDefaultBindings[i] = GetDefaultKeyForAction(i);
    }
    memset(m_aKeyStates, 0, sizeof(m_aKeyStates));
    m_nActiveCount = 0;
}
