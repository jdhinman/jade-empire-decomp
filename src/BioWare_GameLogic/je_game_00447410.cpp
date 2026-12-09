// Function: je_game_00447410
// Address:  0x00447410 (1175 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:06:41.276Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00447410
/*
 * Notes:
 * CCombatCollisionSystem::UpdateNpcCollisions() processes up to 40 active NPC melee combat collision slots stored in CCombatCollisionSystem::m_aNpcPairs[40] at offset +0x1E0 (immediately following the 15 player slots at +0x000, each CCollisionPair being 0x20 bytes with m_idAttacker at +0x00, m_idTarget at +0x04, m_nAttackId at +0x08, m_nHitWindow at +0x10, m_bActive at +0x18, and m_bProcessed at +0x1C).
 * 
 * For each active pair with valid attacker and target object IDs, it resolves both objects through CClientExoApp::GetObjectManager()->GetObjectById() and skips the slot if either is missing, if the attacker is not a CCreature, or if the attacker has combat state 1 or 0x3A. Against a living CCreature target with a valid CHitBoxSet (CCreature+0x37C) and without state 0x37, it sets collision tolerance to 1.0f when attacker m_nSpecialAttackId (CCreature+0x664) is not -1 (otherwise 0.0f), queries CCombatRules::GetHitMask(attackId, hitWindow), and calls CHitBoxSet::TestCollision(). On hit, it selects the highest-priority hit zone (zone 10 overrides all and applies effect 0x5F for 2.0s; zones 5 and 7 override default zones), invokes this->ApplyCreatureHit(i, bestZone, m_aNpcPairs), and clears m_bActive and m_bProcessed.
 * 
 * Against a CPlaceable target with a CHitBoxSet (CPlaceable+0x3C0), it tests collision with 0.0f tolerance. On the first hit box, it offsets the box center (CHitBox+0x60) backward by 0.1f along the camera forward vector (CCamera::GetOrientation().GetForwardVector()), spawns hit VFX 0x2249 via CArea::SpawnHitVFX(), calls ApplyPlaceableHit(), allocates a CEventData (0x34 bytes, EH-guarded) of type 4 with param 0 set to attacker object ID, enqueues it via CClientExoApp::GetEventQueue()->AddEvent() using CEventPtr (whose non-trivial destructor controls argument/receiver evaluation order), and resets the pair.
 * 
 * Codegen note: Compiled with /G7 and /EHsc (sub esp, 0x54). Exact match relies on CCreature::GetHitBoxSet(), CPlaceable::GetHitBoxSet(), CHitBoxSet::GetBoxes(), CClientExoApp::GetEventQueue(), CEventPtr's non-trivial destructor, and CCombatCollisionSystem::ApplyCreatureHit() as a __thiscall member so ECX preserves this across lea edx,[ecx+0x1e0].
 */

#include "je_common.h"

struct CVec3 {
    float x, y, z;

    CVec3() {}
    CVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

CVec3 __cdecl operator*(const CVec3& v, float s);
CVec3 __cdecl operator-(const CVec3& a, const CVec3& b);

struct CQuaternion {
    float w, x, y, z;

    CVec3 GetForwardVector() const;
};

struct CCamera {
    virtual void Unused00();
    virtual void Unused04();
    virtual void Unused08();
    virtual void Unused0C();
    virtual void Unused10();
    virtual void Unused14();
    virtual void Unused18();
    virtual void Unused1C();
    virtual void Unused20();
    virtual void Unused24();
    virtual void Unused28();
    virtual CQuaternion GetOrientation(); // +0x2C
};

struct CHitBox {
    uint8_t m_pad00[0x60];
    CVec3 m_vCenter; // +0x60
};

struct CHitBoxSet {
    uint8_t m_pad00[0x14];
    CHitBox** m_pBoxes; // +0x14
    __forceinline CHitBox** GetBoxes() const { return m_pBoxes; }
    int m_nNumBoxes;    // +0x18

    uint32_t TestCollision(CHitBoxSet* pOther, uint32_t nAttackMask, float fTolerance);
};

struct CCreature {
    virtual void Unused00();
    virtual void Unused04();
    virtual void Unused08();
    virtual void Unused0C();
    virtual void Unused10();
    virtual void Unused14();
    virtual void Unused18();
    virtual void Unused1C();
    virtual void Unused20();
    virtual void Unused24();
    virtual void Unused28();
    virtual void Unused2C();
    virtual void Unused30();
    virtual void Unused34();
    virtual void Unused38();
    virtual void Unused3C();
    virtual void Unused40();
    virtual void Unused44();
    virtual void Unused48();
    virtual void Unused4C();
    virtual void Unused50();
    virtual void Unused54();
    virtual void Unused58();
    virtual void Unused5C();
    virtual void Unused60();
    virtual void Unused64();
    virtual void Unused68();
    virtual void Unused6C();
    virtual void Unused70();
    virtual void Unused74();
    virtual void Unused78();
    virtual void Unused7C();
    virtual void Unused80();
    virtual void Unused84();
    virtual void Unused88();
    virtual void Unused8C();
    virtual void Unused90();
    virtual void Unused94();
    virtual void Unused98();
    virtual void Unused9C();
    virtual void UnusedA0();
    virtual int IsDead(); // +0xA4
    virtual void UnusedA8();
    virtual void UnusedAC();
    virtual void UnusedB0();
    virtual void UnusedB4();
    virtual void UnusedB8();
    virtual void UnusedBC();
    virtual void UnusedC0();
    virtual void UnusedC4();
    virtual void UnusedC8();
    virtual void UnusedCC();
    virtual void UnusedD0();
    virtual void UnusedD4();
    virtual void UnusedD8();
    virtual void UnusedDC();
    virtual void UnusedE0();
    virtual void UnusedE4();
    virtual void UnusedE8();
    virtual void UnusedEC();
    virtual void UnusedF0();
    virtual void UnusedF4();
    virtual void UnusedF8();
    virtual void UnusedFC();
    virtual void Unused100();
    virtual void Unused104();
    virtual void Unused108();
    virtual void Unused10C();
    virtual void Unused110();
    virtual void Unused114();
    virtual void Unused118();
    virtual int GetAttackPower(); // +0x11C

    uint8_t m_pad04[0x378];
    CHitBoxSet* m_pHitBoxSet; // +0x37C
    __forceinline CHitBoxSet* GetHitBoxSet() { return m_pHitBoxSet; }
    uint8_t m_pad380[0x2E4];
    int m_nSpecialAttackId;   // +0x664

    int HasState(int nState);
    void ApplyEffect(int nEffectId, int nParam1, int nParam2, float fDuration);
};

struct CPlaceable {
    uint8_t m_pad00[0x3C0];
    CHitBoxSet* m_pHitBoxSet; // +0x3C0
    __forceinline CHitBoxSet* GetHitBoxSet() { return m_pHitBoxSet; }
    uint8_t m_pad3C4[0x78];
    int m_nHitPoints;         // +0x43C
};

struct CGameObject {
    virtual void Unused00();
    virtual void Unused04();
    virtual void Unused08();
    virtual void Unused0C();
    virtual void Unused10();
    virtual void Unused14();
    virtual CCreature* AsCreature(); // +0x18
    virtual void Unused1C();
    virtual void Unused20();
    virtual void Unused24();
    virtual CGameObject* AsActor();  // +0x28
    virtual void Unused2C();
    virtual void Unused30();
    virtual void Unused34();
    virtual void Unused38();
    virtual CPlaceable* AsPlaceable(); // +0x3C

    uint8_t m_pad04[0x04];
    uint32_t m_nObjectId;     // +0x08
    uint8_t m_pad0C[0x370];
    CHitBoxSet* m_pHitBoxSet; // +0x37C
};

struct CArea {
    void SpawnHitVFX(int nVfxId, int nArg1, int nArg2, const CVec3* pPos, int nArg4, int nArg5);
};

struct CObjectManager {
    uint8_t m_pad00[0x124];
    CCamera* m_pCamera; // +0x124

    CGameObject* GetObjectById(const uint32_t* pId);
    CArea* GetCurrentArea();
};

struct CEventData {
    uint16_t m_nType;
    uint8_t m_pad02[0x32];

    CEventData();
    void SetParam(int nIndex, uint32_t nValue);
};

struct CEventPtr {
    int m_nUnk;
    CEventData* m_pData;

    CEventPtr(CEventData* pData);
    ~CEventPtr();
};

struct CEventQueue {
    void AddEvent(int nArg0, int nArg1, const uint32_t* pSrcId, const uint32_t* pDstId, int nEventType, CEventPtr eventPtr);
};

struct CCombatRules {
    uint32_t GetHitMask(int nAttackId, int nHitWindow);
};

struct CClientExoApp {
    uint8_t m_pad00[0xA0];
    CObjectManager* m_pObjectManager; // +0xA0
    __forceinline CObjectManager* GetObjectManager() { return m_pObjectManager; }
    uint8_t m_padA4[0x04];
    CEventQueue* m_pEventQueue;       // +0xA8
    __forceinline CEventQueue* GetEventQueue() { return m_pEventQueue; }
    CCombatRules* m_pCombatRules;     // +0xAC
    __forceinline CCombatRules* GetCombatRules() { return m_pCombatRules; }
};

extern CClientExoApp* g_pApp;
extern const uint32_t g_idInvalid;
extern const int g_nHitEventType;

struct CCollisionPair {
    uint32_t m_idAttacker; // +0x00
    uint32_t m_idTarget;   // +0x04
    int m_nAttackId;       // +0x08
    int m_nUnk0C;          // +0x0C
    int m_nHitWindow;      // +0x10
    int m_nUnk14;          // +0x14
    int m_bActive;         // +0x18
    int m_bProcessed;      // +0x1C

    void Reset();
};

void __cdecl ApplyPlaceableHit(CCreature* pAttacker, CPlaceable* pTarget, int nAttackId, int nPower);

struct CCombatCollisionSystem {
    CCollisionPair m_aPlayerPairs[15]; // +0x000
    CCollisionPair m_aNpcPairs[40];    // +0x1E0

    void ApplyCreatureHit(int nSlotIdx, int nHitZone, CCollisionPair* pPairs);
    void UpdateNpcCollisions();
};

void CCombatCollisionSystem::UpdateNpcCollisions() {
    CVec3 vHitPos(0.0f, 0.0f, 0.0f);

    for (int i = 0; i < 40; ++i) {
        if (m_aNpcPairs[i].m_idAttacker == g_idInvalid ||
            m_aNpcPairs[i].m_idTarget == g_idInvalid ||
            m_aNpcPairs[i].m_bActive != 1) {
            continue;
        }

        CGameObject* pAttacker = g_pApp->GetObjectManager()->GetObjectById(&m_aNpcPairs[i].m_idAttacker);
        CGameObject* pTarget = g_pApp->GetObjectManager()->GetObjectById(&m_aNpcPairs[i].m_idTarget);
        if (!pAttacker || !pTarget || !pAttacker->AsCreature()) {
            continue;
        }
        if (pAttacker->AsCreature()->HasState(1)) {
            continue;
        }
        if (pAttacker->AsCreature()->HasState(0x3A)) {
            continue;
        }

        if (pTarget->AsCreature() &&
            pTarget->AsCreature()->m_pHitBoxSet &&
            pTarget->AsCreature()->IsDead() != 1 &&
            !pTarget->AsCreature()->HasState(0x37)) {
            float fTolerance = 0.0f;
            if (pAttacker->AsCreature()->m_nSpecialAttackId != -1) {
                fTolerance = 1.0f;
            }

            CCombatRules* pRules = g_pApp->GetCombatRules();
            CHitBoxSet* pTargetBoxes = pTarget->AsCreature()->m_pHitBoxSet;
            CHitBoxSet* pAttackerBoxes = pAttacker->AsCreature()->GetHitBoxSet();
            uint32_t nHitBits = pAttackerBoxes->TestCollision(
                pTargetBoxes,
                pRules->GetHitMask(m_aNpcPairs[i].m_nAttackId, m_aNpcPairs[i].m_nHitWindow),
                fTolerance);
            if (!nHitBits) {
                continue;
            }

            int nBestZone = 0;
            for (int j = 0; j < pTarget->AsCreature()->m_pHitBoxSet->m_nNumBoxes; ++j) {
                if ((nHitBits & (1 << j)) != 0) {
                    switch (j) {
                    case 10:
                        nBestZone = 10;
                        pTarget->AsCreature()->ApplyEffect(0x5F, 1, -1, 2.0f);
                        break;
                    case 5:
                    case 7:
                        if (nBestZone != 10) {
                            nBestZone = j;
                        }
                    default:
                        if (nBestZone != 10 && nBestZone != 5 && nBestZone != 7) {
                            nBestZone = j;
                        }
                        break;
                    }
                }
            }

            ApplyCreatureHit(i, nBestZone, &m_aNpcPairs[0]);
            m_aNpcPairs[i].m_bActive = 0;
            m_aNpcPairs[i].m_bProcessed = 0;
        } else if (pTarget->AsPlaceable()) {
            CHitBoxSet* pPlaceableBoxes = pTarget->AsPlaceable()->GetHitBoxSet();
            if (!pPlaceableBoxes) {
                continue;
            }

            CCombatRules* pRules = g_pApp->GetCombatRules();
            CHitBoxSet* pAttackerBoxes = pAttacker->AsCreature()->GetHitBoxSet();
            uint32_t nHitBits = pAttackerBoxes->TestCollision(
                pPlaceableBoxes,
                pRules->GetHitMask(m_aNpcPairs[i].m_nAttackId, m_aNpcPairs[i].m_nHitWindow),
                0.0f);
            if (!nHitBits) {
                continue;
            }

            for (int j = 0; j < pTarget->AsPlaceable()->GetHitBoxSet()->m_nNumBoxes; ++j) {
                if ((nHitBits & (1 << j)) != 0) {
                    vHitPos = pTarget->AsPlaceable()->GetHitBoxSet()->GetBoxes()[j]->m_vCenter;
                    vHitPos = vHitPos - (g_pApp->GetObjectManager()->m_pCamera->GetOrientation().GetForwardVector() * 0.1f);
                    g_pApp->GetObjectManager()->GetCurrentArea()->SpawnHitVFX(0x2249, 1, 1, &vHitPos, 0, 0);
                    ApplyPlaceableHit(
                        pAttacker->AsCreature(),
                        pTarget->AsPlaceable(),
                        m_aNpcPairs[i].m_nAttackId,
                        pAttacker->AsCreature()->GetAttackPower());

                    CEventData* pEvent = new CEventData();
                    pEvent->m_nType = 4;
                    pEvent->SetParam(0, pAttacker->m_nObjectId);
                    g_pApp->GetEventQueue()->AddEvent(
                        0, 0, &pAttacker->m_nObjectId, &pTarget->m_nObjectId, g_nHitEventType, pEvent);
                    break;
                }
            }

            m_aNpcPairs[i].Reset();
        }
    }
}
