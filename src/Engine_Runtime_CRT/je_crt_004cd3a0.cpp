// Function: je_crt_004cd3a0
// Address:  0x004cd3a0 (641 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:46:53.169Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004cd3a0
/*
 * Notes:
 * CCreature::DoCombatAI (0x004cd3a0, 641 bytes, Engine_Runtime_CRT.cpp) is the per-frame combat AI dispatcher invoked by CCreature::AIUpdate (0x004cd9c0). Calling convention is __thiscall with CCreature* this in ECX, 0 stack parameters, and void return. Key CCreature fields: m_pCombatAnimation (+0x358, CCombatAnimation* with m_nCurrentAnimId at +0x338), m_pCombatData (+0x524), m_nCombatLockCount (+0x5c4), m_bCombatAIDisabled (+0x65c), m_bCombatAIDisabledFromScripting (+0x660), m_nCutsceneMoveId (+0x664, -1 when none), m_bDeferCutsceneMove (+0x668), m_StatusList (+0x678, CStatusList::HasStatus at 0x0058b910), and CPlayerCreature::m_nHenchmanCombatMode (+0x1144); vtable slots +0x28 (AsPlayerCreature) and +0x7c (GetAI). Global g_pAppManager exposes CCampaign* (+0xa0, m_nCombatPauseCount at +0x1ec, GetPlayerCreature at 0x00424700, GetCreature at 0x004611b0) and CRulesSubSystem* (+0xac) -> CCutsceneMoveSystem* (+0x14, GetCutsceneMove 0x00451ad0, ExecuteNextCutsceneMove 0x00451ce0, RemoveCutsceneMove 0x00451bf0). Logic & edge cases: returns immediately if m_pCombatData is null or status 9 (dead) or 8 (KO) is active. If m_nCutsceneMoveId != -1, resolves CCutsceneStyleMove* (m_bWaitingToExecute at +0x20): when waiting and animation/AI/status-7/deferral guards are clear, clears m_bWaitingToExecute and calls ExecuteNextCutsceneMove(id, 1); otherwise if idle, removes the cutscene move via RemoveCutsceneMove(id, 1, 1). Otherwise, when AI is enabled, HasActiveCombatAI (0x00479bc0) holds, lock count < 1, non-player, status 0x3a is absent, and not a player-following henchman (0x004b8920 / 0x004e6cf0), it resolves main (0x00408b00) and background (0x00436a40) targets, runs SetCombatForceAnimate (0x004bed30), and dispatches DoTargettedCombatAI (0x004ca760), DoBackgroundCombatAI (0x004ca8f0), DoNonTargetAI (0x004ca8f0 sibling), or PlayReadyAnimation(-1.0f) (0x00440730) if targets are dead/KO (0x0040ee80). When disabled with an active animation and zero pause count, resets to ready animation. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen note: expressing the waiting check as `(pMove != 0 ? pMove->m_bWaitingToExecute : 0) != 0` resolves the c2.dll callee-saved register priority tie between nCutsceneMoveId and pMove so pMove receives EDI and nCutsceneMoveId receives EBX across all 205/205 instructions with zero reloads.
 */

struct CObjectId {
    unsigned int m_nId;
    CObjectId() {}
    CObjectId(const CObjectId& rOther) {
        if (this != &rOther) {
            m_nId = rOther.m_nId;
        }
    }
};

class CStatusList {
public:
    int HasStatus(int nStatusId);
};

class CCombatAnimation {
public:
    unsigned char m_Pad00[0x338];
    int m_nCurrentAnimId;                // +0x338

    int IsAnimationPlaying();
    void PlayReadyAnimation(float fBlendTime);
};

class CGameObject_AI {
public:
    int GetCurrentActionId();
};

class CCutsceneStyleMove {
public:
    unsigned char m_Pad00[0x20];
    int m_bWaitingToExecute;             // +0x20
};

class CCutsceneMoveSystem {
public:
    CCutsceneStyleMove* GetCutsceneMove(int nMoveId);
    void RemoveCutsceneMove(int nMoveId, int bArg2, int bArg3);
    void ExecuteNextCutsceneMove(int nMoveId, int bArg2);
};

struct CRulesSubSystem {
    unsigned char m_Pad00[0x14];
    CCutsceneMoveSystem* m_pCutsceneMoveSystem; // +0x14
};

class CCreature;

class CCampaign {
public:
    unsigned char m_Pad00[0x1ec];
    unsigned int m_nCombatPauseCount;    // +0x1ec

    CCreature* GetPlayerCreature();
    CCreature* GetCreature(const CObjectId& rObjectId);
};

struct CAppManager {
    unsigned char m_Pad00[0xa0];
    CCampaign* m_pCampaign;              // +0xa0
    unsigned char m_PadA4[0x8];
    CRulesSubSystem* m_pRules;           // +0xac
};

extern CAppManager* g_pAppManager;

class CCreature {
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
    virtual CCreature* AsPlayerCreature();       // +0x28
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
    virtual CGameObject_AI* GetAI();             // +0x7c

    unsigned char m_Pad04[0x354];
    CCombatAnimation* m_pCombatAnimation;        // +0x358
    unsigned char m_Pad35c[0x1c8];
    void* m_pCombatData;                         // +0x524
    unsigned char m_Pad528[0x9c];
    unsigned int m_nCombatLockCount;             // +0x5c4
    unsigned char m_Pad5c8[0x94];
    int m_bCombatAIDisabled;                     // +0x65c
    int m_bCombatAIDisabledFromScripting;        // +0x660
    int m_nCutsceneMoveId;                       // +0x664
    int m_bDeferCutsceneMove;                    // +0x668
    unsigned char m_Pad66c[0xc];
    CStatusList m_StatusList;                    // +0x678
    unsigned char m_Pad679[0xacb];
    unsigned char m_nHenchmanCombatMode;         // +0x1144

    CObjectId GetMainCombatTarget();
    int IsDeadOrKnockedOut();
    CObjectId GetBackgroundCombatTarget();
    int HasActiveCombatAI();
    int IsCurrentHenchman();
    int SetCombatForceAnimate(CCreature* pMainTarget, CCreature* pBackgroundTarget);
    void DoTargettedCombatAI(CCreature* pTarget);
    void DoBackgroundCombatAI(CCreature* pTarget);
    void DoNonTargetAI();
    int GetHenchmanFollowPlayer(int nMode);
    void DoCombatAI();
};

void CCreature::DoCombatAI() {
    if (m_pCombatData == 0 || m_StatusList.HasStatus(9) != 0 || m_StatusList.HasStatus(8) != 0) {
        return;
    }

    int nCutsceneMoveId = m_nCutsceneMoveId;
    if (nCutsceneMoveId != -1) {
        CCutsceneStyleMove* pMove = g_pAppManager->m_pRules->m_pCutsceneMoveSystem->GetCutsceneMove(nCutsceneMoveId);
        if ((pMove != 0 ? pMove->m_bWaitingToExecute : 0) != 0) {
            if (m_pCombatAnimation->IsAnimationPlaying() == 0 &&
                GetAI()->GetCurrentActionId() == 0 &&
                m_StatusList.HasStatus(7) == 0 &&
                m_bDeferCutsceneMove == 0) {
                pMove->m_bWaitingToExecute = 0;
                g_pAppManager->m_pRules->m_pCutsceneMoveSystem->ExecuteNextCutsceneMove(nCutsceneMoveId, 1);
            }
        } else {
            if (m_pCombatAnimation->IsAnimationPlaying() == 0) {
                g_pAppManager->m_pRules->m_pCutsceneMoveSystem->RemoveCutsceneMove(nCutsceneMoveId, 1, 1);
            }
        }
        return;
    }

    if (m_bCombatAIDisabled == 0 && m_bCombatAIDisabledFromScripting == 0 &&
        HasActiveCombatAI() != 0 &&
        m_nCombatLockCount < 1 &&
        AsPlayerCreature() == 0 &&
        m_StatusList.HasStatus(0x3a) == 0) {
        if (IsCurrentHenchman() != 0) {
            CCreature* pPlayer = g_pAppManager->m_pCampaign->GetPlayerCreature();
            if (pPlayer->GetHenchmanFollowPlayer(pPlayer->m_nHenchmanCombatMode) != 0) {
                return;
            }
        }

        CCampaign* pCampaignMain = g_pAppManager->m_pCampaign;
        CCreature* pMainTarget = pCampaignMain->GetCreature(GetMainCombatTarget());
        CCampaign* pCampaignBg = g_pAppManager->m_pCampaign;
        CCreature* pBackgroundTarget = pCampaignBg->GetCreature(GetBackgroundCombatTarget());
        if (SetCombatForceAnimate(pMainTarget, pBackgroundTarget) == 0) {
            return;
        }

        if (pMainTarget != 0) {
            if (pMainTarget->IsDeadOrKnockedOut() == 0) {
                DoTargettedCombatAI(pMainTarget);
                return;
            }
            m_pCombatAnimation->PlayReadyAnimation(-1.0f);
            return;
        }

        if (pBackgroundTarget != 0) {
            if (pBackgroundTarget->IsDeadOrKnockedOut() != 0) {
                m_pCombatAnimation->PlayReadyAnimation(-1.0f);
                return;
            }
            DoBackgroundCombatAI(pBackgroundTarget);
            return;
        }

        DoNonTargetAI();
        return;
    }

    if (m_bCombatAIDisabled != 0 || m_bCombatAIDisabledFromScripting != 0) {
        if (m_pCombatAnimation->m_nCurrentAnimId != -1 && g_pAppManager->m_pCampaign->m_nCombatPauseCount <= 0) {
            m_pCombatAnimation->PlayReadyAnimation(-1.0f);
        }
    }
}
