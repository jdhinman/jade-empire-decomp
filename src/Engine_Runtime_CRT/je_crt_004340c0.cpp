// Function: je_crt_004340c0
// Address:  0x004340c0 (368 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:27:25.856Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004340c0
/*
 * Notes:
 * CTargetManager::CanAutoTarget() / CheckPlayerTargetInvalid() (Engine_Runtime_CRT.cpp, VA 0x004340c0, 368 bytes, 137 instructions) determines whether the primary player's currently locked combat target has become invalid and needs to be re-acquired by CTargetManager::UpdateAutoTarget() (0x00434430). Calling convention: zero-argument function (no stack args, plain ret, 4-byte stack slot via push ecx holding the local CObjectId) returning 1 in EAX if the target should be replaced/re-acquired, or 0 if targeting is disabled or the current target remains valid. Struct layouts and callees: Fetches pPlayer via g_pAppManager->m_pServerExoApp (+0xa0)->GetPrimaryPlayer() (je_game_00424700) and caches pServer in ESI and pPlayer in EDI. On CCreatureObject: m_pCombatState (+0x358, SetStateFlags -> je_crt_004430f0), embedded CTargetTracker m_cTargetTracker (+0x58c, GetTrackedObjectId -> je_game_0046f240, address CSE'd in EBX), m_bAllowTargeting (+0x974), GetCurrentTargetId (je_game_00408b00), IsDead (je_render_0040ee80), HasEffect (je_game_004b81f0), and virtual GetStats() (vtable +0x7c, returning CCreatureStats* with m_nStateType at +0x08). On CGameObject (resolved via pServer->GetGameObject -> je_game_00461950): m_nFlags byte at +0x04 (bit 0x02 marks untargetable/invalid), virtual AsCreature() at vtable +0x18, and virtual AsPlaceable() at vtable +0x3c (CPlaceableObject::m_nPlaceableState at +0x28c). Algorithm & edge cases: Returns 0 immediately when m_bAllowTargeting == 0. Otherwise returns 1 if the tracked object ID equals g_cInvalidObjectId, fails GetGameObject lookup, or has flag bit 0x02 set. For non-placeable (creature) targets (cached in EBP): if pTarget->IsDead(), resets the living player's combat state flags (0, 0) and returns 1; also returns 1 if HasEffect(9) is true or GetStats()->GetStateType() == 5. For placeable targets: returns 1 if m_nPlaceableState == 2 (destroyed/inactive). MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen rationale: Accessing m_pServerExoApp through inline CAppManager::GetServer() and m_nStateType through inline CCreatureStats::GetStateType() resolves MSVC 7.1's Chaitin-Briggs graph-coloring tie-break so all four callee-saved registers map identically to target (pServer=ESI, pPlayer=EDI, &m_cTargetTracker=EBX shrink-wrapped at L11, pTarget=EBP shrink-wrapped at L46) across all 137/137 instructions.
 */

struct CObjectId {
    unsigned int m_nId;
};

extern CObjectId g_cInvalidObjectId;

struct CTargetTracker {
    void GetTrackedObjectId(CObjectId* pOutId);
};

struct CCombatState {
    void SetStateFlags(int nFlagA, int nFlagB);
};

struct CCreatureStats {
    unsigned int m_pad00[2];
    int m_nStateType;

    inline int GetStateType() const {
        return m_nStateType;
    }
};

struct CPlaceableObject {
    unsigned int m_pad00[163];
    int m_nPlaceableState;
};

struct CCreatureObject {
    virtual void VirtualSlot00() = 0; virtual void VirtualSlot01() = 0; virtual void VirtualSlot02() = 0; virtual void VirtualSlot03() = 0;
    virtual void VirtualSlot04() = 0; virtual void VirtualSlot05() = 0; virtual void VirtualSlot06() = 0; virtual void VirtualSlot07() = 0;
    virtual void VirtualSlot08() = 0; virtual void VirtualSlot09() = 0; virtual void VirtualSlot10() = 0; virtual void VirtualSlot11() = 0;
    virtual void VirtualSlot12() = 0; virtual void VirtualSlot13() = 0; virtual void VirtualSlot14() = 0; virtual void VirtualSlot15() = 0;
    virtual void VirtualSlot16() = 0; virtual void VirtualSlot17() = 0; virtual void VirtualSlot18() = 0; virtual void VirtualSlot19() = 0;
    virtual void VirtualSlot20() = 0; virtual void VirtualSlot21() = 0; virtual void VirtualSlot22() = 0; virtual void VirtualSlot23() = 0;
    virtual void VirtualSlot24() = 0; virtual void VirtualSlot25() = 0; virtual void VirtualSlot26() = 0; virtual void VirtualSlot27() = 0;
    virtual void VirtualSlot28() = 0; virtual void VirtualSlot29() = 0; virtual void VirtualSlot30() = 0;
    virtual CCreatureStats* GetStats() = 0;

    unsigned int m_pad04[213];
    CCombatState* m_pCombatState;
    unsigned int m_pad35C[140];
    CTargetTracker m_cTargetTracker;
    unsigned int m_pad590[249];
    int m_bAllowTargeting;

    CObjectId* GetCurrentTargetId(CObjectId* pOutId);
    int IsDead();
    int HasEffect(int nEffectId);
};

struct CGameObject {
    virtual void VirtualSlot00() = 0; virtual void VirtualSlot01() = 0; virtual void VirtualSlot02() = 0; virtual void VirtualSlot03() = 0;
    virtual void VirtualSlot04() = 0; virtual void VirtualSlot05() = 0; virtual CCreatureObject* AsCreature() = 0; virtual void VirtualSlot07() = 0;
    virtual void VirtualSlot08() = 0; virtual void VirtualSlot09() = 0; virtual void VirtualSlot10() = 0; virtual void VirtualSlot11() = 0;
    virtual void VirtualSlot12() = 0; virtual void VirtualSlot13() = 0; virtual void VirtualSlot14() = 0; virtual CPlaceableObject* AsPlaceable() = 0;

    unsigned char m_nFlags;
    unsigned char m_pad05[3];
};

struct CServerExoApp {
    CCreatureObject* GetPrimaryPlayer();
    CGameObject* GetGameObject(const CObjectId* pObjectId);
};

struct CAppManager {
    unsigned int m_pad00[40];
    CServerExoApp* m_pServerExoApp;

    CServerExoApp* GetServer() {
        return m_pServerExoApp;
    }
};

extern CAppManager* g_pAppManager;

int CheckPlayerTargetInvalid() {
    CCreatureObject* pPlayer = g_pAppManager->GetServer()->GetPrimaryPlayer();
    CServerExoApp* pServer = g_pAppManager->GetServer();
    if (pPlayer->m_bAllowTargeting != 0) {
        CObjectId cId;
        pPlayer->m_cTargetTracker.GetTrackedObjectId(&cId);
        if (cId.m_nId == g_cInvalidObjectId.m_nId) {
            return 1;
        }
        pPlayer->m_cTargetTracker.GetTrackedObjectId(&cId);
        if (pServer->GetGameObject(&cId) == 0) {
            return 1;
        }
        pPlayer->m_cTargetTracker.GetTrackedObjectId(&cId);
        if ((pServer->GetGameObject(&cId)->m_nFlags & 2) != 0) {
            return 1;
        }
        pPlayer->m_cTargetTracker.GetTrackedObjectId(&cId);
        if (pServer->GetGameObject(&cId)->AsPlaceable() == 0) {
            CCreatureObject* pTarget = pServer->GetGameObject(pPlayer->GetCurrentTargetId(&cId))->AsCreature();
            if (pTarget->IsDead()) {
                if (!pPlayer->IsDead()) {
                    pPlayer->m_pCombatState->SetStateFlags(0, 0);
                }
                return 1;
            }
            if (pTarget->HasEffect(9)) {
                return 1;
            }
            if (pTarget->GetStats()->GetStateType() == 5) {
                return 1;
            }
        }
        pPlayer->m_cTargetTracker.GetTrackedObjectId(&cId);
        if (pServer->GetGameObject(&cId)->AsPlaceable() != 0) {
            if (pServer->GetGameObject(pPlayer->GetCurrentTargetId(&cId))->AsPlaceable()->m_nPlaceableState == 2) {
                return 1;
            }
        }
        return 0;
    }
    return 0;
}
