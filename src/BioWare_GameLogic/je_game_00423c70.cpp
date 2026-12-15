// Function: je_game_00423c70
// Address:  0x00423c70 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:44:05.371Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00423c70
/*
 * Notes:
 * Queries a combat-style property value (`+0x78`) for a party member slot via `CSWPartyManager::GetMemberStyleProperty(int nStyleIndex, uint32_t nSlotIndex)`.
 * 
 * Role and Subsystem:
 * Part of the party/combat management subsystem in `BioWare_GameLogic.cpp`. Given a combat style index (`nStyleIndex`) and an unsigned party slot index (`nSlotIndex`), this method validates that the slot holds an active creature pointer, retrieves that creature's stats block, looks up the combat style record for `nStyleIndex`, and returns the integer property at offset `+0x78`.
 * 
 * Parameters and Key Struct Layouts:
 * - `this` (`CSWPartyManager*`, in `ECX`): holds `CSWPartyManagerInternal* m_pInternal` at offset `+0x0C`.
 * - `nStyleIndex` (`int`, `[esp+0x4]`): index passed to `CSWCreatureStats::GetCombatStyleInfo`.
 * - `nSlotIndex` (`uint32_t`, `[esp+0x8]`): unsigned index into `m_pInternal->m_pSlots`.
 * - `CSWPartyManagerInternal`: `CSWPartySlotEntry* m_pSlots` at `+0x4C`, `uint32_t m_nNumSlots` at `+0x50`.
 * - `CSWPartySlotEntry` (size `0xBC` / 188 bytes): `CSWCreature* m_pCreature` at `+0x00`.
 * - `CSWCreature`: `CSWCreatureStats* m_pStats` at `+0x0C`.
 * - `CSWCombatStyleInfo`: `int m_nStyleProperty` at `+0x78`.
 * 
 * Algorithm and Edge Cases:
 * 1. Calls the inlined predicate `m_pInternal->HasSlotCreature(nSlotIndex)`, checking `nSlotIndex < m_nNumSlots` and `m_pSlots[nSlotIndex].m_pCreature != NULL`. If out of bounds or empty, returns `0`.
 * 2. Calls the inlined accessor `m_pInternal->GetSlotCreature(nSlotIndex)`, which repeats the bounds check and returns `m_pSlots[nSlotIndex].m_pCreature` (or `NULL`).
 * 3. Loads `pStats = pCreature->m_pStats`, calls `pStats->GetCombatStyleInfo(nStyleIndex)`, and returns `pStyleInfo->m_nStyleProperty`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (`/O2 /Ob2`) computes the 188-byte (`0xBC`) slot stride with `lea eax, [ecx+ecx*2]; shl eax, 4; sub eax, ecx; add eax, eax; add eax, eax` (`((3*i << 4) - i) * 4 = 188*i`), temporarily pushes `esi` only around the `m_pSlots` null comparison, and merges the inlined `GetSlotCreature` arms before dereferencing `pCreature->m_pStats` when `pStats` is bound to a local variable.
 */

struct CSWCombatStyleInfo {
    uint8_t m_pad00[0x78];
    int m_nStyleProperty;
};

class CSWCreatureStats {
public:
    CSWCombatStyleInfo* GetCombatStyleInfo(int nStyleIndex);
};

struct CSWCreature {
    uint8_t m_pad00[0x0c];
    CSWCreatureStats* m_pStats;
};

struct CSWPartySlotEntry {
    CSWCreature* m_pCreature;
    uint8_t m_pad04[0xb8];
};

class CSWPartyManagerInternal {
public:
    uint8_t m_pad00[0x4c];
    CSWPartySlotEntry* m_pSlots;
    uint32_t m_nNumSlots;

    inline bool HasSlotCreature(uint32_t nSlotIndex) {
        return nSlotIndex < m_nNumSlots && m_pSlots[nSlotIndex].m_pCreature != 0;
    }

    inline CSWCreature* GetSlotCreature(uint32_t nSlotIndex) {
        if (nSlotIndex < m_nNumSlots) {
            return m_pSlots[nSlotIndex].m_pCreature;
        }
        return 0;
    }
};

class CSWPartyManager {
public:
    uint8_t m_pad00[0x0c];
    CSWPartyManagerInternal* m_pInternal;

    int GetMemberStyleProperty(int nStyleIndex, uint32_t nSlotIndex);
};

int CSWPartyManager::GetMemberStyleProperty(int nStyleIndex, uint32_t nSlotIndex) {
    if (m_pInternal->HasSlotCreature(nSlotIndex)) {
        CSWCreature* pCreature = m_pInternal->GetSlotCreature(nSlotIndex);
        CSWCreatureStats* pStats = pCreature->m_pStats;
        return pStats->GetCombatStyleInfo(nStyleIndex)->m_nStyleProperty;
    }
    return 0;
}
