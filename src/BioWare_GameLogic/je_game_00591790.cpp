// Function: je_game_00591790
// Address:  0x00591790 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:53:06.293Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00591790
/*
 * Notes:
 * Role & Subsystem:
 * CGameLogicController::IsCurrentSlotInTable (BioWare_GameLogic.cpp) checks whether the controller's active slot pointer currently points to one of the three fixed inline slot entries embedded inside the controller object.
 * 
 * Parameters & Struct Layout:
 * Uses __thiscall with the controller instance in ECX and zero stack parameters (plain ret). Key object fields:
 * - +0x2C (CGameSlotEntry* m_pCurrentSlot): pointer to the currently active slot entry.
 * - +0x1B78 (CGameSlotEntry m_aSlots[3]): inline array of 3 fixed-size slot structures, each 0x514 (1300) bytes wide (spanning +0x1B78 through +0x2AB4).
 * 
 * Algorithm & Side Effects:
 * Pure read-only predicate returning a 32-bit boolean (int32_t: 1 if matched, 0 otherwise). Initializes bFound = 0 and iterates i from 0 to 2 while !bFound, updating bFound = (m_pCurrentSlot == &m_aSlots[i]) on each iteration and advancing the element pointer by 0x514 bytes.
 * 
 * Edge Cases & Invariants:
 * Safely handles a null or external m_pCurrentSlot pointer without dereferencing it (pure address comparison). Early-exits on the next loop header check once bFound becomes non-zero.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2 /Oy /G7, the compiler preserves the running element pointer in ESI starting at [ecx+0x1B78], aligns the loop header with a 3-byte `lea ecx, [ecx+0x0]` NOP, uses `sete al` into zeroed EAX for the 32-bit boolean result, and increments the index via `add edx, 1` in 42 bytes.
 */

#include "je_common.h"

struct CGameSlotEntry {
    unsigned char m_data[0x514];
};

class CGameLogicController {
public:
    unsigned char m_pad00[0x2C];
    CGameSlotEntry* m_pCurrentSlot;
    unsigned char m_pad30[0x1B48];
    CGameSlotEntry m_aSlots[3];

    int32_t IsCurrentSlotInTable();
};

int32_t CGameLogicController::IsCurrentSlotInTable() {
    int32_t bFound = 0;
    for (int32_t i = 0; i < 3 && !bFound; ++i) {
        bFound = (m_pCurrentSlot == &m_aSlots[i]);
    }
    return bFound;
}
