// Function: je_game_004e6c60
// Address:  0x004e6c60 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:36:59.941Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e6c60
/*
 * Notes:
 * Role & Subsystem:
 * Bounds-checked accessor method (CNWSModule::GetPartySlotState) in BioWare_GameLogic.cpp, sibling to adjacent getters/setters on the active server module's fixed 13-entry party/follower table. Returns the 32-bit state field for the requested slot or -1 if out of range.
 * 
 * Parameters & Struct Layout:
 * - Calling convention: __thiscall (this in ECX, 1 stack argument, ret 0x4, returns int32_t in EAX).
 * - nSlotIndex (int32_t, [esp+0x4]): zero-based index into the 13-element party slot array (valid range 0..12 inclusive).
 * - Array layout: 13 entries of size 0x8C (140) bytes starting at offset 0x0A54 on CNWSModule; this method reads offset +0x04 within each entry (effective address this + 0x0A58 + nSlotIndex * 0x8C).
 * 
 * Algorithm & Edge Cases:
 * Performs a signed range check (`nSlotIndex >= 0 && nSlotIndex < 13`). For in-range indices, loads and returns `m_aPartySlots[nSlotIndex].m_nMemberState`. For negative indices or indices >= 13, returns the sentinel value -1 (`0xFFFFFFFF`).
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2) strength-reduces the 140-byte struct stride (140 = 4 * 5 * 7) into `lea eax, [edx*8+0]; sub eax, edx; lea eax, [eax+eax*4]` followed by `[ecx+eax*4+0x0A58]`, and emits a separate tail epilogue `or eax, -1; ret 4` for the out-of-range return path.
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

    int32_t GetPartySlotState(int32_t nSlotIndex);
};

int32_t CNWSModule::GetPartySlotState(int32_t nSlotIndex) {
    if (nSlotIndex >= 0 && nSlotIndex < 13) {
        return this->m_aPartySlots[nSlotIndex].m_nMemberState;
    }
    return -1;
}
