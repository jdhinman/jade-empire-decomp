// Function: je_game_004e6cc0
// Address:  0x004e6cc0 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:18:05.274Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e6cc0
/*
 * Notes:
 * Role & Subsystem:
 * Bounds-checked mutator method on the active server module object (CNWSModule) in BioWare_GameLogic.cpp, invoked by an NWScript command handler (after resolving the module via CServerExoApp) to update a per-slot 32-bit flag/value in the fixed 13-entry party/follower table.
 * 
 * Parameters & Struct Layout:
 * - Calling convention: __thiscall (this in ECX, 2 stack arguments, ret 0x8).
 * - nSlotIndex (int32_t, [esp+0x4]): zero-based index into the 13-element entry array (valid range 0..12 inclusive).
 * - nValue (int32_t, [esp+0x8]): 32-bit integer value to store into the target entry's field.
 * - Array layout: 13 entries of size 0x8C (140) bytes starting around offset 0x0A54 on CNWSModule; adjacent getters access fields at +0x0A54, +0x0A58, and +0x0AAC, placing this target field at +0x58 within each 140-byte entry (effective address this + 0x0AAC + nSlotIndex * 0x8C).
 * 
 * Algorithm & Edge Cases:
 * Performs a signed range check (nSlotIndex >= 0 && nSlotIndex < 13). Out-of-bounds indices (negative or >= 13) silently no-op and return without modifying memory. In-range indices overwrite the 32-bit field directly.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2) strength-reduces the 140-byte struct stride (140 = 4 * 5 * 7) into LEA/SUB/LEA shifts: eax = edx*8 - edx (7x), eax = eax + eax*4 (35x), then scaled index [ecx + eax*4 + 0x0AAC] (140x), interleaving the second argument load between the SUB and second LEA.
 */

#include "je_common.h"

struct CNWSPartyMemberEntry {
    int32_t m_nMemberId;
    int32_t m_nMemberState;
    uint8_t m_pad08[0x50];
    int32_t m_nCustomFlag;
    uint8_t m_pad5C[0x30];
};

class CNWSModule {
public:
    uint8_t m_pad00[0x0A54];
    CNWSPartyMemberEntry m_aPartySlots[13];

    void SetPartySlotFlag(int32_t nSlotIndex, int32_t nValue);
};

void CNWSModule::SetPartySlotFlag(int32_t nSlotIndex, int32_t nValue) {
    if (nSlotIndex >= 0 && nSlotIndex < 13) {
        this->m_aPartySlots[nSlotIndex].m_nCustomFlag = nValue;
    }
}
