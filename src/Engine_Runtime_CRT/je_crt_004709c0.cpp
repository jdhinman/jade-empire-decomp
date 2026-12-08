// Function: je_crt_004709c0
// Address:  0x004709c0 (1089 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:33:45.663Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004709c0
/*
 * Notes:
 * CTargetTracker::UpdateCombatTarget (0x004709c0) executes the per-tick combat target validation, forced-target handling, and probabilistic target-switching state machine for both player and AI combatants in Jade Empire.
 * 
 * Object layout (CTargetTracker, embedded at CGameObject+0x58c):
 * - +0x00: CObjectID m_idCurrentTarget (invalid sentinel at 0x0075b394)
 * - +0x04: short m_nTargetMode (1 = strict engagement retention, 2 = secondary-target retention)
 * - +0x0c: int m_nField0c / +0x10: int m_nLockedFlag (suppresses target-mode drops when non-zero)
 * - +0x18: CObjectID m_idForcedTarget (forced combat override validated via IsValidCombatTarget at 0x004bc760)
 * - +0x1c: int m_nPendingClear (triggers ClearPendingTarget(0) at 0x0046f5b0)
 * - +0x20: int m_nActiveCount (for player/special owners, triggers UpdateActiveTargets at 0x004708f0)
 * - +0x24: int m_nSwitchTimer (incremented every tick while > 0; controls the 120-tick switch cooldown)
 * - +0x28: CGameObject* m_pOwner
 * 
 * Behavior & modding notes:
 * - Early-outs if m_pOwner is null or either disabled flag (+0x65c / +0x660) is set.
 * - Player/special owners (vtable +0x28 non-null) clear their target when IsTargetable (vtable +0x94) returns 0, otherwise refresh active targets.
 * - Owners in state flags 8 or 9 (HasStateFlag at 0x004b81f0) engage the player only if the player is a primary/secondary target and not in cutscene (+0x974 == 0).
 * - Probabilistic aggro switching: when targeting a player/special entity whose focus matches m_idGroupTarget (+0x30) and whose leader targets m_pOwner, rolls a 0.5% per-tick chance (0.005f) to switch and sets m_nSwitchTimer = 1; after 120 ticks on the focus target, rolls a 30% chance (0.3f) to clear m_nSwitchTimer and reacquire via FindBestTarget(1) (0x00470470).
 * - If reacquisition fails while a previous target was held, resets the motion controller cooldown to -1.0f (0x00440730) and clears the owner target (0x0046f1a0).
 */

struct CObjectID {
    unsigned int m_nId;

    CObjectID() {}
    CObjectID(unsigned int nId) : m_nId(nId) {}
    CObjectID(const CObjectID& o) {
        if (this != &o) {
            m_nId = o.m_nId;
        }
    }

    bool operator==(const CObjectID& o) const { return m_nId == o.m_nId; }
    bool operator!=(const CObjectID& o) const { return m_nId != o.m_nId; }
};

extern CObjectID g_InvalidObjectID;
extern unsigned int g_nRawInvalidObjectID;

class CGameObject;

class CRandomHelper {
public:
    int RollChance(float fProb);
};

class CMotionController {
public:
    void SetCooldown(float fVal);
};

class CTargetTracker {
public:
    CObjectID m_idCurrentTarget;      // +0x00
    short m_nTargetMode;              // +0x04
    short m_nPad06;                   // +0x06
    int m_nField08;                   // +0x08
    int m_nField0c;                   // +0x0c
    int m_nLockedFlag;                // +0x10
    int m_nField14;                   // +0x14
    CObjectID m_idForcedTarget;       // +0x18
    int m_nPendingClear;              // +0x1c
    int m_nActiveCount;               // +0x20
    int m_nSwitchTimer;               // +0x24
    CGameObject* m_pOwner;            // +0x28

    void ClearOwnerTarget(CGameObject* pOwner);
    CObjectID GetPrimaryTarget();
    CObjectID GetSecondaryTarget();
    void ResetForcedTarget();
    void ClearPendingTarget(int nFlag);
    void RefreshTargetList();
    void AcquirePlayerTarget(CGameObject* pPlayer);
    void SetCurrentTarget(CObjectID idTarget, int nFlag);
    int FindBestTarget(int bForce);
    void UpdateActiveTargets();
    int UpdateCombatTarget();
};

class CGameObject {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1c();
    virtual void Slot20();
    virtual void Slot24();
    virtual CGameObject* AsPlayerOrSpecial(); // +0x28
    virtual void Slot2c();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3c();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4c();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5c();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6c();
    virtual void Slot70();
    virtual void Slot74();
    virtual void Slot78();
    virtual void Slot7c();
    virtual void Slot80();
    virtual void Slot84();
    virtual void Slot88();
    virtual void Slot8c();
    virtual void Slot90();
    virtual int IsTargetable();               // +0x94

    unsigned char m_Pad04[0x4];
    CObjectID m_idObject;                     // +0x08
    unsigned char m_Pad0c[0x24];
    CObjectID m_idGroupTarget;                // +0x30
    unsigned char m_Pad34[0x324];
    CMotionController* m_pMotionController;   // +0x358
    unsigned char m_Pad35c[0x230];
    CTargetTracker m_TargetTracker;           // +0x58c
    unsigned char m_Pad5b8[0x68];             // +0x5b8..+0x61f (note +0x594/+0x5ac inside!)
    CRandomHelper* m_pRandom;                 // +0x620
    unsigned char m_Pad624[0x38];
    int m_bDisabledA;                         // +0x65c
    int m_bDisabledB;                         // +0x660
    unsigned char m_Pad664[0x310];
    int m_bInCutscene;                        // +0x974

    CObjectID GetAttackTarget();
    int HasCombatFlag();
    void SetCombatTarget(CObjectID idTarget, int nFlag);
    CObjectID GetLeaderTarget();
    int HasStateFlag(int nFlag);
    int IsValidCombatTarget(CGameObject* pTarget);
    CObjectID GetFocusTarget();
};

class CWorldManager {
public:
    CGameObject* GetPlayer();
    CGameObject* GetObjectByID(const CObjectID* pId);
};

struct CAppGlobals {
    unsigned char m_Pad00[0xa0];
    CWorldManager* m_pWorld;
};

extern CAppGlobals* g_pAppGlobals;

static int IsOwnerBlocked(CGameObject* pObj) { return pObj->HasStateFlag(9) != 0 || pObj->HasStateFlag(8) != 0; }

int CTargetTracker::UpdateCombatTarget() {
    if (m_pOwner == 0 || m_pOwner->m_bDisabledA != 0 || m_pOwner->m_bDisabledB != 0) {
        return 0;
    }

    if (m_nSwitchTimer > 0) {
        m_nSwitchTimer++;
    }

    if (m_pOwner->AsPlayerOrSpecial() != 0) {
        CGameObject* pCurrent = g_pAppGlobals->m_pWorld->GetObjectByID(&m_idCurrentTarget);
        if (pCurrent != 0 && pCurrent->IsTargetable() == 0) {
            SetCurrentTarget(g_InvalidObjectID, 0);
            return 0;
        }
        if (m_nActiveCount > 0) {
            UpdateActiveTargets();
        }
        return 0;
    }

    if (IsOwnerBlocked(m_pOwner)) {
        if (m_pOwner->HasCombatFlag() != 0 && m_nLockedFlag != 0) {
            RefreshTargetList();
            return 0;
        }
        CGameObject* pPlayer = g_pAppGlobals->m_pWorld->GetPlayer();
        if (GetPrimaryTarget().m_nId != pPlayer->m_idObject.m_nId) {
            unsigned int idPlayer = pPlayer->m_idObject.m_nId;
            if (GetSecondaryTarget().m_nId != idPlayer) {
                return 0;
            }
        }
        if (pPlayer->m_bInCutscene != 0) {
            return 0;
        }
        AcquirePlayerTarget(pPlayer);
        m_pOwner->SetCombatTarget(CObjectID(g_nRawInvalidObjectID), 0);
        return 0;
    }

    RefreshTargetList();

    if (m_nPendingClear != 0) {
        ClearPendingTarget(0);
    }

    if (m_idForcedTarget != g_InvalidObjectID) {
        CGameObject* pForced = g_pAppGlobals->m_pWorld->GetObjectByID(&m_idForcedTarget);
        if (m_pOwner->IsValidCombatTarget(pForced) == 0) {
            ResetForcedTarget();
            m_idCurrentTarget = g_InvalidObjectID;
            goto ReacquireTarget;
        }
        if (m_idForcedTarget != m_idCurrentTarget) {
            m_idCurrentTarget = g_InvalidObjectID;
            goto ReacquireTarget;
        }
    }

    if (m_idCurrentTarget != g_InvalidObjectID) {
        CGameObject* pTarget = g_pAppGlobals->m_pWorld->GetObjectByID(&m_idCurrentTarget);
        if (pTarget != 0 && pTarget->m_TargetTracker.m_nField08 != 0) {
            goto ReacquireTarget;
        }

        if (m_nLockedFlag == 0 && m_nField0c == 0 && m_nTargetMode == 1) {
            if (pTarget == 0) {
                goto ReacquireTarget;
            }
            if (!(pTarget->GetAttackTarget() == m_pOwner->m_idObject ||
                  (pTarget->AsPlayerOrSpecial() != 0 && pTarget->m_TargetTracker.m_nActiveCount > 0) ||
                  (pTarget->AsPlayerOrSpecial() != 0 && pTarget->AsPlayerOrSpecial()->m_bInCutscene == 0) ||
                  (pTarget->AsPlayerOrSpecial() != 0 && pTarget->GetAttackTarget() == g_InvalidObjectID))) {
                goto ReacquireTarget;
            }
        } else if (m_nLockedFlag == 0 && m_nField0c == 0 && m_nTargetMode == 2) {
            if (pTarget == 0 ||
                (pTarget->GetAttackTarget() != m_pOwner->m_idObject &&
                 pTarget->m_TargetTracker.GetSecondaryTarget() != g_InvalidObjectID)) {
                goto ReacquireTarget;
            }
        }

        if (pTarget != 0) {
            CGameObject* pPlayer = g_pAppGlobals->m_pWorld->GetPlayer();
            if ((pPlayer != 0 && pPlayer->GetAttackTarget() == m_pOwner->m_idObject) || m_nSwitchTimer > 0) {
                CObjectID idFocus = pPlayer->GetFocusTarget();
                if (idFocus != g_InvalidObjectID) {
                    if (pTarget->AsPlayerOrSpecial() != 0) {
                        CWorldManager* pWorld = g_pAppGlobals->m_pWorld;
                        CGameObject* pFocusObj = pWorld->GetObjectByID(&idFocus);
                        if (pFocusObj != 0) {
                            unsigned int nGroup = m_pOwner->m_idGroupTarget.m_nId;
                            if (nGroup == idFocus.m_nId &&
                                pFocusObj->GetLeaderTarget() == m_pOwner->m_idObject &&
                                m_pOwner->m_pRandom->RollChance(0.005f) != 0) {
                                m_pOwner->SetCombatTarget(idFocus, 0);
                                m_nSwitchTimer = 1;
                                return 1;
                            }
                        }
                    } else {
                        if (pTarget->m_idObject == idFocus &&
                            m_nSwitchTimer > 120 &&
                            m_pOwner->m_pRandom->RollChance(0.3f) != 0) {
                            m_nSwitchTimer = 0;
                            goto ReacquireTarget;
                        }
                    }
                }
            }

            if (m_pOwner->IsValidCombatTarget(pTarget) != 0) {
                return 1;
            }
        }
    }

ReacquireTarget:
    int nFound = FindBestTarget(1);
    if (nFound == 0 && m_idCurrentTarget != g_InvalidObjectID) {
        m_pOwner->m_pMotionController->SetCooldown(-1.0f);
        ClearOwnerTarget(m_pOwner);
    }
    return nFound;
}
