// Function: je_game_004b61e0
// Address:  0x004b61e0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:00:13.856Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b61e0
/*
 * Notes:
 * Signed bounds-checked element accessor (CCombatMoveList::GetSlot) for a BioWare game-logic array storing 24-byte (0x18) combat move slot records, falling back to element 0 when out of bounds.
 * 
 * Parameters and struct layout:
 * - this (ECX): pointer to the list container.
 * - nIndex ([esp+0x4]): signed 32-bit zero-based element index.
 * - Offset +0x00 (m_nCount): signed 32-bit element count.
 * - Offset +0x04 (m_pSlots): pointer to the contiguous array of 0x18-byte SCombatMoveSlot elements.
 * 
 * Algorithm and codegen:
 * - Checks nIndex >= 0 (test eax, eax; jl) and nIndex < m_nCount (cmp eax, [ecx]; jge).
 * - When in bounds, loads m_pSlots (+0x04) into ECX and computes &m_pSlots[nIndex] using strength-reduced 24-byte scaling: lea eax, [eax+eax*2] (nIndex * 3) followed by lea eax, [ecx+eax*8] (base + nIndex * 24).
 * - When out of bounds, falls back to returning m_pSlots (+0x04) directly, returning via ret 0x4 (__thiscall).
 */

struct SCombatMoveSlot {
    unsigned char m_data[0x18];
};

class CCombatMoveList {
public:
    int m_nCount;
    SCombatMoveSlot* m_pSlots;

    SCombatMoveSlot* GetSlot(int nIndex);
};

SCombatMoveSlot* CCombatMoveList::GetSlot(int nIndex)
{
    if (nIndex >= 0 && nIndex < m_nCount)
    {
        return &m_pSlots[nIndex];
    }
    return m_pSlots;
}
