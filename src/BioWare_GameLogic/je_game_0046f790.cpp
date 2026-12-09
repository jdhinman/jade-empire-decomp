// Function: je_game_0046f790
// Address:  0x0046f790 (910 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:01:19.585Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0046f790
/*
 * Notes:
 * CTargetingComponent::UpdateTargetSwap (0x0046f790, 910 bytes) manages combat target handoff and re-acquisition for AI creatures participating in Jade Empire's squad/attacker-slot targeting system.
 * 
 * Parameters & Data Layout:
 * - __thiscall on CTargetingComponent (embedded at CCreature+0x58c): m_oidTarget (+0x00, uint32_t), m_wTargetType (+0x04, uint16_t; 1 indicates a creature target), m_bCanPassTarget (+0x0c), m_bIsActiveAttacker (+0x10), m_bHasPassedTarget (+0x14 / CCreature+0x5a0), m_nGroupId (+0x18 / CCreature+0x5a4), and m_pOwner (+0x28, CCreature*).
 * - CCreature holds m_oidObject (+0x08), world m_vPosition (+0x44), embedded m_targeting (+0x58c), and m_pSquadSlot (+0x620, CSquadSlot* containing m_fDistToTarget at +0x14 and m_fBaseDist at +0x98).
 * - Uses g_pApp->m_pWorld (+0xa0) to query the player creature, active area index, and area creature list (type 2 = creatures).
 * 
 * Algorithm & Side Effects:
 * 1. Early-outs if m_pOwner is null or neither m_bCanPassTarget nor m_bIsActiveAttacker is set.
 * 2. Target Handoff Path (m_bCanPassTarget && !m_bHasPassedTarget): If the owner drifted beyond m_fBaseDist + 3.0f from its target or has incapacitating status effect 1 or 0x3a, iterates all creatures in the active area (type 2) to find another eligible creature (not m_pOwner, lacking effects 9, 8, 1, 0x3a, either ungrouped or passing CanAcceptTarget(), and able to target the player) whose distance to the player is strictly less than m_pOwner's m_fDistToTarget. On match, assigns the player as the candidate's target, clears the owner's target to g_oidInvalid, marks m_bHasPassedTarget = 1, and returns.
 * 3. Active Attacker Release/Fallback Path (m_bIsActiveAttacker): Resolves the player's current targeting component target (pOther). If pOther exists and either the owner has effect 1/0x3a, is farther than pOther, is dead/dying, or pOther has recovered within m_fBaseDist + 3.0f without effects 1/0x3a, clears this component's target and resets pOther->m_targeting.m_bHasPassedTarget = 0. If pOther is null and the owner is dead/dying, clears its target and scans active area creatures for a valid replacement to assign the player as target.
 * 
 * Compiler & ABI Details:
 * - Compiled with MSVC 7.1 /O2; stack frame is 0x18 bytes (pPlayer, nAreaIdx/oidTarget, saved this, and a 12-byte GameVec3 temporary for operator-).
 * - Inline CGameArea::GetObjectId() + CGameWorld::GetActiveAreaIndex() reproduces lea ecx,[eax+0x8] and reuses zeroed ebp for the initial index push. Non-POD GameVec3 enables return-value elision before Vector3Length, and CObjectId's self-assignment-checked copy constructor reproduces the inline cmp/je/mov sequence.
 */

#include "je_common.h"

extern uint32_t g_oidInvalid;
extern uint32_t g_nInvalidGroup;

struct CObjectId {
    uint32_t m_nId;

    inline CObjectId() : m_nId(g_oidInvalid) {}

    inline CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }

    uint32_t GetAreaIndex();
};

struct GameVec3 {
    float x, y, z;
    GameVec3() {}
};

GameVec3 operator-(const GameVec3& a, const GameVec3& b);
extern "C" float Vector3Length(const GameVec3& v);

struct CGameArea {
    uint8_t m_pad00[0x8];
    CObjectId m_oidArea;
    inline CObjectId& GetObjectId() { return m_oidArea; }
};

struct CSquadSlot {
    uint8_t m_pad00[0x14];
    float m_fDistToTarget;
    uint8_t m_pad18[0x80];
    float m_fBaseDist;
};

class CCreature;

class CTargetingComponent {
public:
    uint32_t m_oidTarget;
    uint16_t m_wTargetType;
    uint8_t m_pad06[0x6];
    int m_bCanPassTarget;
    int m_bIsActiveAttacker;
    int m_bHasPassedTarget;
    uint32_t m_nGroupId;
    uint8_t m_pad1c[0xc];
    CCreature* m_pOwner;

    int CanAcceptTarget();
    void SetTargetId(CObjectId oid);

    inline CObjectId GetTargetId() const {
        CObjectId oid;
        if (m_wTargetType == 1) {
            oid.m_nId = m_oidTarget;
        }
        return oid;
    }

    void UpdateTargetSwap();
};

class CCreature {
public:
    uint8_t m_pad00[0x8];
    CObjectId m_oidObject;
    uint8_t m_pad0c[0x38];
    GameVec3 m_vPosition;
    uint8_t m_pad50[0x53c];
    CTargetingComponent m_targeting;
    uint8_t m_pad5b8[0x68];
    CSquadSlot* m_pSquadSlot;

    int HasEffect(int nEffectId);
    int CanTargetCreature(CCreature* pTarget);
    int IsDeadOrDying();
};

struct CGameWorld {
    CGameArea* GetActiveArea();
    inline uint32_t GetActiveAreaIndex() { return GetActiveArea()->GetObjectId().GetAreaIndex(); }
    CCreature* GetPlayerCreature();
    CCreature* GetAreaCreatureByIndex(uint32_t nAreaIdx, int nType, int nIdx);
    CCreature* GetCreatureById(const CObjectId& oid);
};

struct CAppBase {
    uint8_t m_pad00[0xa0];
    CGameWorld* m_pWorld;
};

extern CAppBase* g_pApp;

void CTargetingComponent::UpdateTargetSwap() {
    if (!m_pOwner) {
        return;
    }

    if (!m_bCanPassTarget && !m_bIsActiveAttacker) {
        return;
    }

    CGameWorld* pWorld = g_pApp->m_pWorld;
    CCreature* pPlayer = pWorld->GetPlayerCreature();

    if (m_bCanPassTarget && !m_bHasPassedTarget) {
        if (m_pOwner->m_pSquadSlot->m_fBaseDist + 3.0f < m_pOwner->m_pSquadSlot->m_fDistToTarget ||
            m_pOwner->HasEffect(1) == 1 ||
            m_pOwner->HasEffect(0x3a) == 1) {
            uint32_t nAreaIdx = g_pApp->m_pWorld->GetActiveAreaIndex();
            int nIdx = 0;
            CCreature* pCand = pWorld->GetAreaCreatureByIndex(nAreaIdx, 2, nIdx);
            while (pCand) {
                if (pCand != m_pOwner &&
                    !pCand->HasEffect(9) &&
                    !pCand->HasEffect(8) &&
                    (pCand->m_targeting.m_nGroupId == g_nInvalidGroup || pCand->m_targeting.CanAcceptTarget()) &&
                    !pCand->HasEffect(1) &&
                    !pCand->HasEffect(0x3a) &&
                    pCand->CanTargetCreature(pPlayer)) {
                    if (Vector3Length(pCand->m_vPosition - pPlayer->m_vPosition) < m_pOwner->m_pSquadSlot->m_fDistToTarget) {
                        pCand->m_targeting.SetTargetId(pPlayer->m_oidObject);
                        m_pOwner->m_targeting.SetTargetId(CObjectId());
                        m_bHasPassedTarget = 1;
                        return;
                    }
                }
                ++nIdx;
                pCand = pWorld->GetAreaCreatureByIndex(nAreaIdx, 2, nIdx);
            }
            return;
        }
    }

    if (m_bIsActiveAttacker) {
        CObjectId oidTarget = pPlayer->m_targeting.GetTargetId();
        CCreature* pOther = pWorld->GetCreatureById(oidTarget);
        if (pOther) {
            if (m_pOwner->HasEffect(1) == 1 ||
                m_pOwner->HasEffect(0x3a) == 1 ||
                m_pOwner->m_pSquadSlot->m_fDistToTarget > pOther->m_pSquadSlot->m_fDistToTarget ||
                m_pOwner->IsDeadOrDying() == 1 ||
                (pOther->m_pSquadSlot->m_fBaseDist + 3.0f > pOther->m_pSquadSlot->m_fDistToTarget &&
                 !pOther->HasEffect(1) &&
                 !pOther->HasEffect(0x3a))) {
                SetTargetId(CObjectId());
                pOther->m_targeting.m_bHasPassedTarget = 0;
                return;
            }
        } else {
            if (m_pOwner->IsDeadOrDying() == 1) {
                SetTargetId(CObjectId());
                uint32_t nAreaIdx = g_pApp->m_pWorld->GetActiveAreaIndex();
                int nIdx = 0;
                CCreature* pCand = pWorld->GetAreaCreatureByIndex(nAreaIdx, 2, nIdx);
                while (pCand) {
                    if (!pCand->HasEffect(9) &&
                        !pCand->HasEffect(8) &&
                        pCand != m_pOwner &&
                        !pCand->HasEffect(1) &&
                        !pCand->HasEffect(0x3a) &&
                        pCand->CanTargetCreature(pPlayer)) {
                        pCand->m_targeting.SetTargetId(pPlayer->m_oidObject);
                        return;
                    }
                    ++nIdx;
                    pCand = pWorld->GetAreaCreatureByIndex(nAreaIdx, 2, nIdx);
                }
            }
        }
    }
}
