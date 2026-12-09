// Function: je_crt_004ceb00
// Address:  0x004ceb00 (158 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:59:37.768Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ceb00
/*
 * Notes:
 * CCreatureObject::SurrenderToNeutral cancels combat and clears combat links on the creature, optionally cancels combat on the player creature if the two are hostile (reputation <= 50), and switches this creature's faction to neutral (ID 50).
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): polymorphic `CCreatureObject*` with:
 *   - vtable `+0x7C` (slot 31): `GetFaction()` returning `CFactionInfo*` (holding `int m_nFactionID` at `+0x08` and `NotifyFactionChange(int, int)`)
 *   - `+0x08`: `uint32_t m_nObjectID`
 * - `g_pGameApp`: global application singleton holding `CObjectManager* m_pObjectManager` (`+0xA0`) with `GetPlayerCreature()`.
 * - `g_pFactionRules`: global faction rules singleton embedding `CFactionTable m_FactionTable` at `+0x04` (`uint8_t GetReputation(int, int)`).
 * 
 * Algorithm and Side Effects:
 * 1. Calls `CancelCombat(0)` and `ClearCombatLinks()` on `this`.
 * 2. Retrieves `pPlayer = g_pGameApp->m_pObjectManager->GetPlayerCreature()`.
 * 3. If `pPlayer != 0`, `m_nObjectID != pPlayer->m_nObjectID`, and `g_pFactionRules != 0`, queries `GetReputation(GetFaction()->m_nFactionID, pPlayer->GetFaction()->m_nFactionID)`. When `<= 50` (`0x32`, unsigned `uint8_t`), calls `pPlayer->CancelCombat(0)` and `pPlayer->ClearCombatLinks()`.
 * 4. If `GetFaction() != 0`, invokes `GetFaction()->NotifyFactionChange(m_nFactionID, 50)` and sets `m_nFactionID = 50`.
 * 
 * Compiler Notes:
 * Capturing `nPlayerFaction` and `nMyFaction` in locals before calling `GetReputation` makes MSVC 7.1 `/O2` lazily push `ebx` to hold `nPlayerFaction` across the second virtual `GetFaction()` call and pop `ebx` prior to the `ja` check.
 */

#include "je_common.h"

struct CFactionTable {
    uint8_t GetReputation(int nFactionA, int nFactionB);
};

struct CFactionRules {
    uint8_t m_pad00[0x04];
    CFactionTable m_FactionTable;
};

extern CFactionRules* g_pFactionRules;

struct CFactionInfo {
    uint8_t m_pad00[0x08];
    int m_nFactionID;

    void NotifyFactionChange(int nOldFaction, int nNewFaction);
    void SetFactionID(int nNewFaction) {
        NotifyFactionChange(m_nFactionID, nNewFaction);
        m_nFactionID = nNewFaction;
    }
};

struct CCreatureObject {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30();
    virtual CFactionInfo* GetFaction(); // +0x7C (slot 31)

    uint8_t m_pad04[0x04];
    uint32_t m_nObjectID;

    void CancelCombat(int bUnused);
    void ClearCombatLinks();
    void SurrenderToNeutral();
};

struct CObjectManager {
    CCreatureObject* GetPlayerCreature();
};

struct CGameApp {
    uint8_t m_pad00[0xA0];
    CObjectManager* m_pObjectManager;
};

extern CGameApp* g_pGameApp;

void CCreatureObject::SurrenderToNeutral() {
    CancelCombat(0);
    ClearCombatLinks();

    CCreatureObject* pPlayer = g_pGameApp->m_pObjectManager->GetPlayerCreature();
    if (pPlayer != 0 && m_nObjectID != pPlayer->m_nObjectID && g_pFactionRules != 0) {
        int nPlayerFaction = pPlayer->GetFaction()->m_nFactionID;
        int nMyFaction = GetFaction()->m_nFactionID;
        if (g_pFactionRules->m_FactionTable.GetReputation(nMyFaction, nPlayerFaction) <= 50) {
            pPlayer->CancelCombat(0);
            pPlayer->ClearCombatLinks();
        }
    }

    if (GetFaction() != 0) {
        GetFaction()->SetFactionID(50);
    }
}
