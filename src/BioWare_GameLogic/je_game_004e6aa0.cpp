// Function: je_game_004e6aa0
// Address:  0x004e6aa0 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:16:10.509Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e6aa0
/*
 * Notes:
 * BioWare Aurora Engine creature/combat slot setter (BioWare_GameLogic.cpp, VA 0x004e6aa0, 39 bytes): `void CCreatureCombatData::SetSlotValue(int nIndex, int nValue)`, a `__thiscall` bounds-checked mutator that writes a 32-bit value into a fixed-size array of 13 (`0xd`) entries of stride 140 bytes (`0x8c`).
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): pointer to `CCreatureCombatData`.
 * - `CCombatSlotEntry m_aSlots[13]` (`this+0xa84`, element size `0x8c` = 140 bytes): fixed-size table of 13 slot records, with `int m_nValue` at `+0x00` of each record (equivalently any field at offset `0xa84 + nIndex * 0x8c` within the enclosing object).
 * - `int nIndex` (`[esp+0x04]`): signed 32-bit slot index; valid range is `[0, 12]`.
 * - `int nValue` (`[esp+0x08]`): 32-bit value to store.
 * 
 * Algorithm & Side Effects:
 * - Validates `nIndex >= 0 && nIndex < 13` using signed comparisons (`test edx, edx; jl` and `cmp edx, 0xd; jge`).
 * - If out of range, returns immediately without modifying object state.
 * - If in range, stores `nValue` into `m_aSlots[nIndex].m_nValue` (`this + 0xa84 + nIndex * 140`).
 * 
 * Compiler Codegen Notes (MSVC .NET 2003 /O2):
 * - Strength-reduces the constant multiply by 140 (`0x8c = 4 * 5 * 7`) into `lea eax, [edx*8+0]; sub eax, edx` (`7 * nIndex`), `lea eax, [eax+eax*4]` (`35 * nIndex`), and scaled indexed addressing `[ecx+eax*4+0xa84]` (`140 * nIndex + 0xa84`), avoiding an `imul` instruction.
 */

struct CCombatSlotEntry {
    int m_nValue;
    unsigned char m_pad04[0x88];
};

class CCreatureCombatData {
public:
    unsigned char m_pad00[0xa84];
    CCombatSlotEntry m_aSlots[13];

    void SetSlotValue(int nIndex, int nValue);
};

void CCreatureCombatData::SetSlotValue(int nIndex, int nValue) {
    if (nIndex >= 0 && nIndex < 13) {
        m_aSlots[nIndex].m_nValue = nValue;
    }
}
