// Function: je_crt_004bbe30
// Address:  0x004bbe30 (239 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:19:57.271Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bbe30
/*
 * Notes:
 * OnHitOffAnimEvent (VA 0x004bbe30, Engine_Runtime_CRT.cpp) is the __cdecl animation-event callback invoked when a creature's melee attack animation reaches its HitOff keyframe, clearing active hit-detection tracking entries for that attacker and notifying the combat event pipeline that the hit window has closed.
 * 
 * Parameters & Key Offsets:
 * - pAnimNode ([esp+4]), pEventData ([esp+8]): unused animation callback context parameters.
 * - pCreature ([esp+12]): attacking CSWSCreature*; +0x08 CObjectId m_oid, +0x358 CCombatController* m_pCombatController, +0x678 CCreatureFlagSet m_flagSet, vtable +0x11C GetActiveStyleId().
 * - g_pAppManager (0x0076c924): +0xA0 CServerExoApp*, +0xAC CCombatSystem* (+0x10 SHitTrackEntry* m_pHitTracks).
 * - SHitTrackEntry (stride 0x20): +0x00 CObjectId m_oidAttacker, +0x18 uint32_t m_nHitActive, +0x1C uint32_t m_nHitMask.
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if pCreature is null or if m_flagSet.HasFlag(0x37) (0x0058b910) is set.
 * 2. Selects the hit-track range based on whether oidCreature matches the player creature from GetPlayerCreature (0x00424700): 15 entries starting at m_pHitTracks[0] for the player, or 40 entries starting at m_pHitTracks[15] (+0x1E0) for NPCs.
 * 3. Scans the selected range and zeroes m_nHitActive and m_nHitMask for every entry matching oidCreature.
 * 4. If m_pCombatController->GetCurrentAttackIndex() (0x00440a50) >= 0, queries LookupAttackHitGroup (0x0043f4c0) with the attack index and active style ID and calls NotifyHitWindowEnded(oidCreature, nHitGroup, 0) (0x005039c0).
 * 
 * Compiler Codegen Notes:
 * CObjectId's inline self-check copy constructor (if (this != &other) m_nId = other.m_nId) reproduces both the reused dead-parameter slot check at entry and the pass-by-value check before NotifyHitWindowEnded. Using inline CAppManager::GetCombatSystem() aligns the exact scratch register phase across all three accesses.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;

    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }

    bool operator==(const CObjectId& other) const {
        return m_nId == other.m_nId;
    }
};

struct SHitTrackEntry {
    CObjectId m_oidAttacker;
    uint32_t m_pad04[5];
    uint32_t m_nHitActive;
    uint32_t m_nHitMask;
};

class CCombatSystem {
public:
    uint8_t m_pad00[0x10];
    SHitTrackEntry* m_pHitTracks;

    int32_t LookupAttackHitGroup(int32_t nAttackIndex, uint32_t nStyleId);
};

class CCombatController {
public:
    int32_t GetCurrentAttackIndex();
};

class CCreatureFlagSet {
public:
    int32_t HasFlag(int32_t nFlagId);
};

class CSWSCreature {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51();
    virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63();
    virtual void V64(); virtual void V65(); virtual void V66(); virtual void V67();
    virtual void V68(); virtual void V69(); virtual void V70();
    virtual uint32_t GetActiveStyleId();

    uint32_t m_pad04;
    CObjectId m_oid;
    uint8_t m_pad0C[0x34C];
    CCombatController* m_pCombatController;
    uint8_t m_pad35C[0x31C];
    CCreatureFlagSet m_flagSet;
};

class CServerExoApp {
public:
    CSWSCreature* GetPlayerCreature();
};

class CAppManager {
public:
    uint8_t m_pad00[0xA0];
    CServerExoApp* m_pServerExoApp;
    uint8_t m_padA4[0x8];
    CCombatSystem* m_pCombatSystem;

    CCombatSystem* GetCombatSystem() { return m_pCombatSystem; }
};

extern CAppManager* g_pAppManager;

extern void NotifyHitWindowEnded(CObjectId oidCreature, int32_t nHitGroup, int32_t bHitOn);

void OnHitOffAnimEvent(void* pAnimNode, void* pEventData, CSWSCreature* pCreature) {
    if (!pCreature) {
        return;
    }

    CObjectId oidCreature(pCreature->m_oid);
    if (pCreature->m_flagSet.HasFlag(0x37)) {
        return;
    }

    SHitTrackEntry* pTracks;
    int32_t nTrackCount;
    if (oidCreature.m_nId == g_pAppManager->m_pServerExoApp->GetPlayerCreature()->m_oid.m_nId) {
        pTracks = g_pAppManager->GetCombatSystem()->m_pHitTracks;
        nTrackCount = 15;
    } else {
        pTracks = g_pAppManager->GetCombatSystem()->m_pHitTracks + 15;
        nTrackCount = 40;
    }

    for (int32_t i = 0; i < nTrackCount; ++i) {
        if (pTracks[i].m_oidAttacker == oidCreature) {
            pTracks[i].m_nHitActive = 0;
            pTracks[i].m_nHitMask = 0;
        }
    }

    if (pCreature->m_pCombatController->GetCurrentAttackIndex() >= 0) {
        int32_t nAttackIdx = pCreature->m_pCombatController->GetCurrentAttackIndex();
        int32_t nHitGroup = g_pAppManager->GetCombatSystem()->LookupAttackHitGroup(nAttackIdx, pCreature->GetActiveStyleId());
        NotifyHitWindowEnded(oidCreature, nHitGroup, 0);
    }
}
