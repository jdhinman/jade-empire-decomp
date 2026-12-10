// Function: je_ai_00444ef0
// Address:  0x00444ef0 (245 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:57:21.837Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00444ef0
/*
 * Notes:
 * CHitTrackTable::RegisterNpcHitTrack (combat AI / hit-tracking subsystem) registers a pending hostile NPC attack entry targeting the player creature in the upper 40-slot bank of a fixed 55-entry hit-track table.
 * 
 * Parameters:
 * - this (ecx): CHitTrackTable instance holding an array of 55 SHitTrackSlot entries (0x20 bytes each). Indices 0..14 (offsets 0x000..0x1DF) are reserved for player/primary tracks, while indices 15..54 (offsets 0x1E0..0x6DF) store NPC-against-player tracks.
 * - oidAttacker ([esp+0x10]): 4-byte CObjectId passed by value identifying the attacking creature.
 * - nAttackId ([esp+0x14]), nStyleId ([esp+0x18]), nFlags ([esp+0x1C]), bIsSpecial ([esp+0x20]): attack metadata written into the allocated slot.
 * 
 * Algorithm & Side Effects:
 * 1. Resolves oidAttacker through g_pAppManager->GetServerExoApp()->GetGameObject(oidAttacker) and invokes virtual slot +0x28 (IsPlayerOrExcluded). If non-zero, returns immediately without modifying the table.
 * 2. Scans NPC slots i = 0..39 (table indices i + 15, stride 0x20 bytes). For each slot it checks AreObjectsHostile(oidAttacker, GetPlayerCreature()->m_oid) and tests whether both m_oidAttacker (+0x00) and m_oidTarget (+0x04) equal g_oidInvalid (0xFFFFFFFF).
 * 3. On the first matching empty slot, records m_oidAttacker, re-queries the player creature for m_oidTarget (+0x04), writes nAttackId (+0x08), nStyleId (+0x0C), nFlags (+0x10), and bIsSpecial (+0x14), and breaks out of the loop. If all 40 NPC slots are occupied or hostility fails, the call exits silently.
 * 
 * Compiler Codegen Notes:
 * Inline CAppManager::GetServerExoApp() aligns the eax/edx/ecx prologue register selection, CObjectId's self-checking copy constructor reproduces the exact pass-by-value cmp/je copies for AreObjectsHostile, and storing GetPlayerCreature() in a local CGameObject* pPlayer before writing m_oidTarget preserves the exact post-call lea ecx, [esi+ebx] address computation.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;

    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

extern uint32_t g_oidInvalid;

class CGameObject {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09();
    virtual int32_t IsPlayerOrExcluded();

    uint32_t m_pad04;
    CObjectId m_oid;
};

class CServerExoApp {
public:
    CGameObject* GetGameObject(const CObjectId& oid);
    CGameObject* GetPlayerCreature();
};

class CAppManager {
public:
    uint8_t m_pad00[0xA0];
    CServerExoApp* m_pServerExoApp;

    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
};

extern CAppManager* g_pAppManager;
extern int32_t AreObjectsHostile(CObjectId oidA, CObjectId oidB);

struct SHitTrackSlot {
    CObjectId m_oidAttacker;
    CObjectId m_oidTarget;
    uint32_t m_nAttackId;
    uint32_t m_nStyleId;
    uint32_t m_nFlags;
    uint8_t m_bIsSpecial;
    uint8_t m_pad15[0xB];
};

class CHitTrackTable {
public:
    SHitTrackSlot m_aSlots[55];

    void RegisterNpcHitTrack(CObjectId oidAttacker, uint32_t nAttackId, uint32_t nStyleId, uint32_t nFlags, uint8_t bIsSpecial);
};

void CHitTrackTable::RegisterNpcHitTrack(CObjectId oidAttacker, uint32_t nAttackId, uint32_t nStyleId, uint32_t nFlags, uint8_t bIsSpecial) {
    if (g_pAppManager->GetServerExoApp()->GetGameObject(oidAttacker)->IsPlayerOrExcluded()) {
        return;
    }

    for (int32_t i = 0; i < 40; ++i) {
        if (AreObjectsHostile(oidAttacker, g_pAppManager->GetServerExoApp()->GetPlayerCreature()->m_oid) &&
            m_aSlots[i + 15].m_oidAttacker.m_nId == g_oidInvalid &&
            m_aSlots[i + 15].m_oidTarget.m_nId == g_oidInvalid) {
            m_aSlots[i + 15].m_oidAttacker = oidAttacker;
            CGameObject* pPlayer = g_pAppManager->GetServerExoApp()->GetPlayerCreature();
            m_aSlots[i + 15].m_oidTarget = pPlayer->m_oid;
            m_aSlots[i + 15].m_nAttackId = nAttackId;
            m_aSlots[i + 15].m_nStyleId = nStyleId;
            m_aSlots[i + 15].m_nFlags = nFlags;
            m_aSlots[i + 15].m_bIsSpecial = bIsSpecial;
            break;
        }
    }
}
