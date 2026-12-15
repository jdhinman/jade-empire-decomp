// Function: je_ui_00436800
// Address:  0x00436800 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:45:09.329Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00436800
/*
 * Notes:
 * Queries a combat-style rank/property field (`+0x18`) for a party member slot via `CSWPartyManager::GetMemberStyleRank(int nStyleIndex, uint32_t nSlotIndex)`.
 * 
 * Role and Subsystem:
 * Used by the UI/menu subsystem (`UI_GUI_Menus.cpp`) when displaying or inspecting a party member's combat style attributes. Given a combat style index (`nStyleIndex`) and an unsigned party slot index (`nSlotIndex`), this method verifies that the slot contains a valid creature pointer, obtains that creature's `CSWCreatureStats` block, looks up the combat style record via `GetCombatStyleInfo`, and returns the integer value at offset `+0x18`.
 * 
 * Parameters and Key Struct Layouts:
 * - `this` (`CSWPartyManager*`, in `ECX`): stores `CSWPartyManagerInternal* m_pInternal` at `+0x0C`.
 * - `nStyleIndex` (`int`, `[esp+0x4]`): combat style index passed to `CSWCreatureStats::GetCombatStyleInfo`.
 * - `nSlotIndex` (`uint32_t`, `[esp+0x8]`): unsigned index into `m_pInternal->m_pSlots`.
 * - `CSWPartyManagerInternal`: `CSWPartySlotEntry* m_pSlots` at `+0x4C`, `uint32_t m_nNumSlots` at `+0x50`.
 * - `CSWPartySlotEntry` (size `0xBC` / 188 bytes): `CSWCreature* m_pCreature` at `+0x00`.
 * - `CSWCreature`: `CSWCreatureStats* m_pStats` at `+0x0C`.
 * - `CSWCombatStyleInfo`: `int m_nStyleRank` at `+0x18`.
 * 
 * Algorithm and Edge Cases:
 * 1. Calls the inlined predicate `m_pInternal->HasSlotCreature(nSlotIndex)` to validate `nSlotIndex < m_nNumSlots` and `m_pSlots[nSlotIndex].m_pCreature != NULL`; returns `0` if invalid or empty.
 * 2. Calls the inlined accessor `m_pInternal->GetSlotCreature(nSlotIndex)`, repeating the bounds check to fetch `m_pSlots[nSlotIndex].m_pCreature`.
 * 3. Reads `pStats = pCreature->m_pStats`, invokes `pStats->GetCombatStyleInfo(nStyleIndex)`, and returns `pStyleInfo->m_nStyleRank`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (`/O2 /Ob2`) computes the 188-byte (`0xBC`) slot offset via `lea eax, [ecx+ecx*2]; shl eax, 4; sub eax, ecx; add eax, eax; add eax, eax`, shrink-wraps `push esi / pop esi` around the `m_pSlots` null test, and merges the inlined `GetSlotCreature` arms before loading `pCreature->m_pStats` when bound to a local `pStats` pointer.
 */

struct CSWCombatStyleInfo {
    uint8_t m_pad00[0x18];
    int m_nStyleRank;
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

    int GetMemberStyleRank(int nStyleIndex, uint32_t nSlotIndex);
};

int CSWPartyManager::GetMemberStyleRank(int nStyleIndex, uint32_t nSlotIndex) {
    if (m_pInternal->HasSlotCreature(nSlotIndex)) {
        CSWCreature* pCreature = m_pInternal->GetSlotCreature(nSlotIndex);
        CSWCreatureStats* pStats = pCreature->m_pStats;
        return pStats->GetCombatStyleInfo(nStyleIndex)->m_nStyleRank;
    }
    return 0;
}
