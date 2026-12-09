// Function: je_crt_004caa00
// Address:  0x004caa00 (207 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:46:07.721Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004caa00
/*
 * Notes:
 * CCombatBehavior::AcquireDefaultTarget clears the actor's current combat target action and, if no pending action remains, acquires either the player character or the player's owning target creature. Key offsets on CCombatBehavior are m_ObjectId (+0x08), m_pMover (+0x358), m_pController (+0x620), and m_Flags (+0x678).
 * 
 * It first invokes m_pController->ClearTargetAction(m_ObjectId, g_InvalidObjectId, 0) (passing both SObjectId structs by value using SObjectId's self-assignment-checked copy constructor) and calls m_pController->ResetState(). If m_pController->HasPendingAction(1) returns zero, it queries the current player creature via g_pGameApp->m_pWorld->GetPlayer(). When a player exists, it checks m_Flags.HasFlag(0x35): if set, it calls EngageTarget(pPlayer, 1, 1) and sets m_pMover->SetTargetDistance(-1.0f); otherwise it queries pPlayer->m_OwnerInfo.GetOwnerId() (at player +0x58c), resolves the creature via pWorld->GetCreatureById(&ownerId), and engages that creature via EngageTarget(pOwner, 1, 0) if non-null. Caching g_pGameApp->m_pWorld in a local pWorld pointer aligns MSVC 7.1's edx/eax scratch register phase at GetCreatureById.
 */

struct SObjectId {
    int m_nId;
    SObjectId() {}
    SObjectId(const SObjectId& rhs) {
        if (this != &rhs) {
            m_nId = rhs.m_nId;
        }
    }
};

extern SObjectId g_InvalidObjectId;

class CTargetOwnerInfo {
public:
    SObjectId GetOwnerId();
};

class CGameCreature {
public:
    unsigned char m_pad00[0x58c];
    CTargetOwnerInfo m_OwnerInfo;
};

class CGameWorld {
public:
    CGameCreature* GetPlayer();
    CGameCreature* GetCreatureById(const SObjectId* pId);
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CGameWorld* m_pWorld;
};

extern CGameApp* g_pGameApp;

class CActionController {
public:
    void ClearTargetAction(SObjectId selfId, SObjectId targetId, int nFlags);
    void ResetState();
    int HasPendingAction(int bCheck);
};

class CCreatureMover {
public:
    void SetTargetDistance(float fDist);
};

class CStateFlagSet {
public:
    int HasFlag(int nFlag);
};

class CCombatBehavior {
public:
    unsigned char m_pad00[0x8];
    SObjectId m_ObjectId;
    unsigned char m_pad0c[0x34c];
    CCreatureMover* m_pMover;
    unsigned char m_pad35c[0x2c4];
    CActionController* m_pController;
    unsigned char m_pad624[0x54];
    CStateFlagSet m_Flags;

    void EngageTarget(CGameCreature* pTarget, int bFlag1, int bFlag2);
    void AcquireDefaultTarget();
};

void CCombatBehavior::AcquireDefaultTarget() {
    m_pController->ClearTargetAction(m_ObjectId, g_InvalidObjectId, 0);
    m_pController->ResetState();

    if (!m_pController->HasPendingAction(1)) {
        CGameCreature* pPlayer = g_pGameApp->m_pWorld->GetPlayer();
        if (pPlayer) {
            if (m_Flags.HasFlag(0x35)) {
                EngageTarget(pPlayer, 1, 1);
                m_pMover->SetTargetDistance(-1.0f);
            } else {
                SObjectId ownerId = pPlayer->m_OwnerInfo.GetOwnerId();
                CGameWorld* pWorld = g_pGameApp->m_pWorld;
                CGameCreature* pOwner = pWorld->GetCreatureById(&ownerId);
                if (pOwner) {
                    EngageTarget(pOwner, 1, 0);
                }
            }
        }
    }
}
