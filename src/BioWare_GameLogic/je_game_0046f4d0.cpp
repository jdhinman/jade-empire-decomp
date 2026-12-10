// Function: je_game_0046f4d0
// Address:  0x0046f4d0 (113 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:37:20.428Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0046f4d0
/*
 * Notes:
 * Subsystem: BioWare Game Logic / Combat AI Target Acquisition & Faction Check (BioWare_GameLogic.cpp).
 * Role: CCombatTargetTracker::TryAcquireHostileTarget(unsigned long nCandidateId) validates a candidate target actor ID against the owner's combat state and faction matrix, locking it as m_nTargetObjectId if hostile.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CCombatTargetTracker* AI/combat targeting component.
 *   - +0x18: unsigned long m_nTargetObjectId (updated to nCandidateId on success).
 *   - +0x28: CCombatActor* m_pOwner (owning creature/actor).
 * - CCombatActor: vtable +0x28 (IsIncapacitated / cannot-target state check); vtable +0x7c (GetFactionInfo returning CFactionInfo* with int m_nFactionId at +0x08).
 * - g_pAppManager (0x76c924): +0xa0 holds CGameEngine* (GetActorById at 0x4611b0).
 * - g_pRulesManager (0x76c928): +0x04 embeds CFactionMatrix whose AreFriendly(ownerFaction, candFaction) at 0x455f40 checks friendliness.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes bResult = 0 and resolves pCandidate = g_pAppManager->GetGameEngine()->GetActorById(&nCandidateId).
 * 2. Verifies pCandidate is non-NULL and !m_pOwner->IsIncapacitated().
 * 3. Fetches faction IDs for both pCandidate and m_pOwner and queries g_pRulesManager->m_factionMatrix.AreFriendly(nOwnerFaction, nCandFaction).
 * 4. If not friendly, stores nCandidateId into m_nTargetObjectId and sets bResult = 1.
 * 5. Returns bResult.
 * 
 * Edge Cases & Modding Notes:
 * - Leaves m_nTargetObjectId untouched whenever the candidate is invalid, the owner is incapacitated, or the two factions are friendly.
 * - Modders tweaking AI hostility or faction diplomacy tables affect target lock-on directly through the AreFriendly() check here.
 * - Compiler codegen: initializing int bResult = 0 and assigning bResult = 1 on success (with single return bResult) allocates bResult to EBX and produces MSVC 7.1's exact dual-epilogue (mov eax, 1 vs mov eax, ebx) across all 45 instructions.
 */

struct CFactionInfo {
    unsigned char m_pad00[0x08];
    int m_nFactionId;
};

class CCombatActor {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0; virtual void Pad03() = 0;
    virtual void Pad04() = 0; virtual void Pad05() = 0; virtual void Pad06() = 0; virtual void Pad07() = 0;
    virtual void Pad08() = 0; virtual void Pad09() = 0;
    virtual int IsIncapacitated() = 0;
    virtual void Pad11() = 0; virtual void Pad12() = 0; virtual void Pad13() = 0; virtual void Pad14() = 0;
    virtual void Pad15() = 0; virtual void Pad16() = 0; virtual void Pad17() = 0; virtual void Pad18() = 0;
    virtual void Pad19() = 0; virtual void Pad20() = 0; virtual void Pad21() = 0; virtual void Pad22() = 0;
    virtual void Pad23() = 0; virtual void Pad24() = 0; virtual void Pad25() = 0; virtual void Pad26() = 0;
    virtual void Pad27() = 0; virtual void Pad28() = 0; virtual void Pad29() = 0; virtual void Pad30() = 0;
    virtual CFactionInfo* GetFactionInfo() = 0;
};

class CFactionMatrix {
public:
    bool AreFriendly(int nFactionA, int nFactionB);
};

struct CRulesManager {
    int m_nHeader;
    CFactionMatrix m_factionMatrix;
};

class CGameEngine {
public:
    CCombatActor* GetActorById(const unsigned long* pObjectId);
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CGameEngine* m_pGameEngine;

    CGameEngine* GetGameEngine() { return m_pGameEngine; }
};

extern CAppManager* g_pAppManager;
extern CRulesManager* g_pRulesManager;

class CCombatTargetTracker {
public:
    unsigned char m_pad00[0x18];
    unsigned long m_nTargetObjectId;
    unsigned char m_pad1c[0x0c];
    CCombatActor* m_pOwner;

    int TryAcquireHostileTarget(unsigned long nCandidateId);
};

int CCombatTargetTracker::TryAcquireHostileTarget(unsigned long nCandidateId) {
    int bResult = 0;
    CCombatActor* pCandidate = g_pAppManager->GetGameEngine()->GetActorById(&nCandidateId);
    if (pCandidate != 0 && !m_pOwner->IsIncapacitated()) {
        int nCandFaction = pCandidate->GetFactionInfo()->m_nFactionId;
        int nOwnerFaction = m_pOwner->GetFactionInfo()->m_nFactionId;
        if (!g_pRulesManager->m_factionMatrix.AreFriendly(nOwnerFaction, nCandFaction)) {
            m_nTargetObjectId = nCandidateId;
            bResult = 1;
        }
    }
    return bResult;
}
