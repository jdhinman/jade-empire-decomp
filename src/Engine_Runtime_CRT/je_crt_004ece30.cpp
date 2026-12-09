// Function: je_crt_004ece30
// Address:  0x004ece30 (155 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:38:24.830Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ece30
/*
 * Notes:
 * Subsystem: Area Encounter Group Effects (`CAreaEncounterManager`, `CGroupList`, `CEncounterGroup`, `CCreature`).
 * 
 * Role: `CAreaEncounterManager::DisableGroupEffects()` (`__thiscall`, 0 stack parameters) is the exact mirror of `EnableGroupEffects()` (`0x4ecd90`): it iterates through every active encounter group in the area and disables state effect `0x3f` (`bEnable = 0`, duration `-1`, parameter `2.0f`) on every creature belonging to each group.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`, spilled to `[esp+0x8]` after `push ebp; push edi`): `CAreaEncounterManager` instance.
 *   - `+0x550`: `CGroupList* m_pGroupList` (`m_nGroupCount` at `+0x0`, `GetGroup(int, int)` at `0x4fc6b0`).
 * - `CEncounterGroup`:
 *   - `+0x1b8`: `CGroupMembers* m_pMembers` (`m_nMemberCount` at `+0x28`, `GetMemberID(int)` at `0x4fba30` returning non-POD `CObjectID` by value via hidden return pointer).
 * - `g_pApp` (`0x76c924`) -> `GetGame()` (`+0xa0`): `CGameManager::GetCreatureByID(const CObjectID&)` (`0x4611b0`).
 * - `CCreature::ApplyStateEffect(0x3f, 0, -1, 2.0f)` (`0x4be030`, where `0x40000000` is IEEE 754 `2.0f`).
 * 
 * Algorithm & Side Effects:
 * 1. Loops `i` (`ebp`) from `0` while `i < m_pGroupList->m_nGroupCount`, retrieving `pGroup = m_pGroupList->GetGroup(i, 1)`.
 * 2. For each non-null `pGroup` with non-null `pGroup->m_pMembers`, loops `j` (`esi`) from `0` while `j < pGroup->m_pMembers->m_nMemberCount`.
 * 3. Resolves `pCreature = g_pApp->GetGame()->GetCreatureByID(pGroup->m_pMembers->GetMemberID(j))` and, if non-null, calls `pCreature->ApplyStateEffect(0x3f, 0, -1, 2.0f)`.
 * 
 * Compiler Codegen Notes:
 * Inlining `g_pApp->GetGame()` evaluates `pGame` into `edi` prior to calling `GetMemberID(j)`, forcing `this` to spill to `[esp+0x8]` alongside the 4-byte `CObjectID` return temporary (`sub esp, 0x8`), reproducing every instruction and alignment padding identically to `EnableGroupEffects`.
 */

struct CObjectID {
    unsigned int m_nID;

    CObjectID() {}
};

struct CCreature {
    void ApplyStateEffect(int nEffectType, int bEnable, int nDuration, float fParam);
};

struct CGameManager {
    CCreature* GetCreatureByID(const CObjectID& oid);
};

struct CClientApp {
    unsigned char m_pad00[0xa0];
    CGameManager* m_pGame;

    CGameManager* GetGame() { return m_pGame; }
};

extern CClientApp* g_pApp;

struct CGroupMembers {
    unsigned char m_pad00[0x28];
    int m_nMemberCount;

    CObjectID GetMemberID(int nIndex);
};

struct CEncounterGroup {
    unsigned char m_pad00[0x1b8];
    CGroupMembers* m_pMembers;
};

struct CGroupList {
    int m_nGroupCount;

    CEncounterGroup* GetGroup(int nIndex, int bActiveOnly);
};

class CAreaEncounterManager {
public:
    unsigned char m_pad00[0x550];
    CGroupList* m_pGroupList;

    void DisableGroupEffects();
};

void CAreaEncounterManager::DisableGroupEffects() {
    for (int i = 0; i < m_pGroupList->m_nGroupCount; ++i) {
        CEncounterGroup* pGroup = m_pGroupList->GetGroup(i, 1);
        if (pGroup && pGroup->m_pMembers) {
            for (int j = 0; j < pGroup->m_pMembers->m_nMemberCount; ++j) {
                CCreature* pCreature = g_pApp->GetGame()->GetCreatureByID(
                    pGroup->m_pMembers->GetMemberID(j));
                if (pCreature) {
                    pCreature->ApplyStateEffect(0x3f, 0, -1, 2.0f);
                }
            }
        }
    }
}
