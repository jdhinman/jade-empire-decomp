// Function: je_crt_0043e280
// Address:  0x0043e280 (1372 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:14:37.344Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0043e280
/*
 * Notes:
 * Role & Subsystem:
 * CCombatPlanQueue::ExecuteNextStep (0x0043e280) is the central AI combat plan dispatcher in the Jade Empire creature/AI combat subsystem. Given a creature pointer (CJECreature* pCreature), it validates plan execution state, clears any stale pending action or flag, refreshes the top planned step, and dispatches across a 6-entry jump table (step types 0..5) before decrementing or removing the top plan step and trimming oversized queues.
 * 
 * Parameters & Key Struct Offsets:
 * - this (CCombatPlanQueue*, ecx/esi): inherits or embeds CExoArrayList<CPlanStep> at +0x00 (m_nCount at +0x00, 12-byte CPlanStep entries: m_nParam +0x00, m_nType +0x04, m_fValue +0x08), m_bFlag0C at +0x0c, m_nField10 at +0x10, m_bHasPendingAction at +0x14.
 * - pCreature (CJECreature*, stack +4/edi): m_pCombatState at +0x358, m_nStance (uint16_t) at +0x384, m_nHealTimer (uint32_t) at +0x5bc, m_nBlockTimer (uint32_t) at +0x5c0, m_pAIController at +0x620; virtual slots +0xe0 (GetMaxHitPoints), +0x11c (GetActiveStyleIndex), +0x124 (GetActiveStyleSubMode), +0x13c (GetStats).
 * - CAIController (ebp): m_nField10 (+0x10), m_nState (+0xc4), m_bFlagE8 (+0xe8), m_nRepeatCount (+0x144), m_nField150 (+0x150), m_bFlag15C (+0x15c).
 * - CActionRequest (0x40 bytes on stack at [esp+0x20]): m_nActionID (+0x00), m_nStyle (+0x08), m_nSubMode (+0x0c), m_nPriority (+0x20).
 * 
 * Algorithm & Dispatch Cases:
 * 1. Early guards: aborts if !CanProcessPlan(pCreature) or queue is empty (m_nCount - 1 < 0). If creature has state 0x3f, resets combat timer to -1.0f and returns.
 * 2. Pre-dispatch cleanup: cancels pending action (-1) if m_bHasPendingAction, clears pAI->m_bFlag15C if set, calls PrepareNextStep, exits AI state 3 if the new top step is not type 0, and resets pAI->m_bFlagE8 = 0.
 * 3. Jump table switch on top step m_nType (0..5):
 *    - Case 0: executes movement step via TryExecuteMove0; on success sets m_bFlagE8 = 1 and m_nState = 3.
 *    - Case 1: dispatches special actions (-1..-4) via ExecuteSpecialAction; otherwise initializes CActionRequest (priority 2, updating m_nStance when action is 0x4a), stores m_nRepeatCount, and queues via CCombatState::QueueAction (zeroing repeat count on failure); sets m_nState = 1.
 *    - Case 2: scales m_fValue by difficulty 2DA table 0x5d column 0xa, clamps non-positive results to 0.0f, stores m_nBlockTimer, then either calls SetTimer(-1.0f) for action 0x6f or queues a priority-0xc CActionRequest; sets m_nState = 5.
 *    - Case 3: if pAI->m_nField10 != 0 and current HP < max HP, clamps heal amount to missing HP, verifies amount > 1 and current Chi > amount * m_fHealChiRate, applies heal effect (5, 1, -1, 2.0f), computes heal tick duration from max HP * (m_fHealRatePct * 0.01f) and g_pAppManager->m_fTickTime, stores m_nHealTimer, and sets m_nState = 2.
 *    - Case 4: no-op break.
 *    - Case 5: if CanSwitchStyle succeeds, calls CStyleManager::SwitchStyle, sets m_bFlag0C = 1, clears m_nField10 and pAI->m_nField150, and starts style switch; sets m_nState = 0.
 * 4. Post-step update: for type 5 steps, decrements m_fValue by 1.0f and retains the step while >= 1.0f; otherwise removes the top step. Trims the queue whenever m_nCount > 10.
 * 
 * Compiler Codegen Notes:
 * Compiled under MSVC 7.1 /O2 /G7 (0x50 stack frame, zero SEH). Using uint32_t for m_nHealTimer and m_nBlockTimer reproduces the non-folded fistp [esp+0x1c] -> mov reg -> store sequences, while int i = m_nCount; GetStep(i + (-1)) matches all 14 add eax, -1 index computations and lea/test/jl top-index guards.
 */

typedef int BOOL;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

struct CActionRequest {
    int m_nActionID;
    int m_nField04;
    int m_nStyle;
    uint8_t m_nSubMode;
    uint8_t m_pad0d;
    uint16_t m_pad0e;
    int m_nField10;
    int m_nField14;
    int m_nField18;
    int m_nField1c;
    int m_nPriority;
    int m_nField24;
    int m_nField28;
    int m_nField2c;
    int m_nField30;
    int m_nField34;
    int m_nField38;
    int m_nField3c;

    CActionRequest();
};

struct CCombatStats {
    uint8_t m_pad00[0x68];
    float m_fHealRatePct;
    float m_fHealChiRate;
};

struct CCombatState {
    void SetTimer(float fTime);
    BOOL QueueAction(CActionRequest* pReq, int nFlag);
};

struct CAIController {
    uint8_t m_pad00[0x10];
    int m_nField10;
    uint8_t m_pad14[0xb0];
    int m_nState;
    uint8_t m_padC8[0x20];
    int m_bFlagE8;
    uint8_t m_padEC[0x58];
    int m_nRepeatCount;
    uint8_t m_pad148[0x08];
    int m_nField150;
    uint8_t m_pad154[0x08];
    int m_bFlag15C;

    void CancelAction(int nParam);
    void ClearFlag15C();
    void ExitState3();
    void ExecuteSpecialAction(int nAction);
    BOOL CanSwitchStyle(int nStyle);
};

class CJECreature {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual void VFunc29() {}
    virtual void VFunc30() {}
    virtual void VFunc31() {}
    virtual void VFunc32() {}
    virtual void VFunc33() {}
    virtual void VFunc34() {}
    virtual void VFunc35() {}
    virtual void VFunc36() {}
    virtual void VFunc37() {}
    virtual void VFunc38() {}
    virtual void VFunc39() {}
    virtual void VFunc40() {}
    virtual void VFunc41() {}
    virtual void VFunc42() {}
    virtual void VFunc43() {}
    virtual void VFunc44() {}
    virtual void VFunc45() {}
    virtual void VFunc46() {}
    virtual void VFunc47() {}
    virtual void VFunc48() {}
    virtual void VFunc49() {}
    virtual void VFunc50() {}
    virtual void VFunc51() {}
    virtual void VFunc52() {}
    virtual void VFunc53() {}
    virtual void VFunc54() {}
    virtual void VFunc55() {}
    virtual uint32_t GetMaxHitPoints();
    virtual void VFunc57() {}
    virtual void VFunc58() {}
    virtual void VFunc59() {}
    virtual void VFunc60() {}
    virtual void VFunc61() {}
    virtual void VFunc62() {}
    virtual void VFunc63() {}
    virtual void VFunc64() {}
    virtual void VFunc65() {}
    virtual void VFunc66() {}
    virtual void VFunc67() {}
    virtual void VFunc68() {}
    virtual void VFunc69() {}
    virtual void VFunc70() {}
    virtual int GetActiveStyleIndex();
    virtual void VFunc72() {}
    virtual int GetActiveStyleSubMode();
    virtual void VFunc74() {}
    virtual void VFunc75() {}
    virtual void VFunc76() {}
    virtual void VFunc77() {}
    virtual void VFunc78() {}
    virtual CCombatStats* GetStats();

    BOOL HasState(int nState);
    int GetCurrentHitPoints();
    int GetCurrentChi();
    void ApplyHealEffect(int nType, int nArg1, int nArg2, float fVal);

    uint8_t m_pad04[0x354];
    CCombatState* m_pCombatState;
    uint8_t m_pad35c[0x28];
    uint16_t m_nStance;
    uint8_t m_pad386[0x236];
    uint32_t m_nHealTimer;
    uint32_t m_nBlockTimer;
    uint8_t m_pad5c4[0x5c];
    CAIController* m_pAIController;

    void SetBlockTimer(int nTicks) { m_nBlockTimer = nTicks; }
    void SetHealTimer(int nTicks) { m_nHealTimer = nTicks; }
};

struct C2DATable {
    void GetFloat(int nRow, int nCol, float* pOut);
};

struct C2DARegistry {
    C2DATable* GetTable(int nTableID);
};

struct C2DAManager {
    C2DARegistry* m_pRegistry;
};

extern C2DAManager* g_p2DAManager;

struct CStyleManager {
    void SwitchStyle(int nStyleID, CJECreature* pCreature);
};

struct CStyleSubsystem {
    uint8_t m_pad00[0x0c];
    CStyleManager* m_pStyleMgr;
};

struct CGameSettings {
    uint8_t m_pad00[0xb0];
    int m_nDifficulty;
};

struct CAppManager {
    uint8_t m_pad00[0x20];
    float m_fTickTime;
    uint8_t m_pad24[0x88];
    CStyleSubsystem* m_pStyleSubsystem;
    uint8_t m_padB0[0x08];
    CGameSettings* m_pGameSettings;
};

extern CAppManager* g_pAppManager;

struct CPlanStep {
    int m_nParam;
    int m_nType;
    float m_fValue;
};

class CCombatPlanQueue {
public:
    void ExecuteNextStep(CJECreature* pCreature);

    BOOL CanProcessPlan(CJECreature* pCreature);
    void PrepareNextStep(CJECreature* pCreature);
    CPlanStep* GetStep(int nIndex);
    CPlanStep* GetTopStep() { int i = m_nCount; return GetStep(i + (-1)); }
    int GetTopIndex() { return m_nCount - 1; }
    BOOL TryExecuteMove0(CJECreature* pCreature);
    int StartStyleSwitch(CJECreature* pCreature, int nStyleID);
    void RemoveStep(int nIndex);
    void TrimQueue();

    int m_nCount;
    uint8_t m_pad04[0x08];
    int m_bFlag0C;
    int m_nField10;
    int m_bHasPendingAction;
};

void CCombatPlanQueue::ExecuteNextStep(CJECreature* pCreature) {
    CCombatState* pCombat = pCreature->m_pCombatState;
    CAIController* pAI = pCreature->m_pAIController;
    int nStyle = pCreature->GetActiveStyleIndex();

    if (!CanProcessPlan(pCreature)) {
        return;
    }
    if (GetTopIndex() < 0) {
        return;
    }
    if (pCreature->HasState(0x3f)) {
        pCreature->m_pCombatState->SetTimer(-1.0f);
        return;
    }

    if (m_bHasPendingAction) {
        pCreature->m_pAIController->CancelAction(-1);
        m_bHasPendingAction = 0;
    }
    if (pAI->m_bFlag15C) {
        pAI->ClearFlag15C();
    }
    PrepareNextStep(pCreature);

    if (pAI->m_nState == 3 && GetTopIndex() >= 0 && GetTopStep()->m_nType != 0) {
        pAI->ExitState3();
    }

    pAI->m_bFlagE8 = 0;
    if (GetTopIndex() < 0) {
        return;
    }

    switch (GetTopStep()->m_nType) {
    case 0:
        if (TryExecuteMove0(pCreature)) {
            pAI->m_bFlagE8 = 1;
            pAI->m_nState = 3;
        }
        break;

    case 1: {
        int nParam = GetTopStep()->m_nParam;
        if (nParam == -1 || nParam == -2 || nParam == -3 || nParam == -4) {
            pAI->ExecuteSpecialAction(GetTopStep()->m_nParam);
        } else {
            CActionRequest req;
            int nIdx = GetTopIndex();
            int nMove = GetStep(nIdx)->m_nParam;
            if (nMove == 0x4a) {
                pCreature->m_nStance = (uint16_t)nMove;
            }
            req.m_nActionID = nMove;
            req.m_nStyle = nStyle;
            req.m_nSubMode = (uint8_t)pCreature->GetActiveStyleSubMode();
            req.m_nPriority = 2;
            pAI->m_nRepeatCount = (int)GetStep(nIdx)->m_fValue;
            if (!pCombat->QueueAction(&req, 0)) {
                pAI->m_nRepeatCount = 0;
            }
        }
        pAI->m_nState = 1;
        break;
    }

    case 2: {
        CActionRequest req;
        int nAction = GetTopStep()->m_nParam;
        float fMult = GetTopStep()->m_fValue;
        CGameSettings* pSettings = g_pAppManager->m_pGameSettings;
        int nDiff = pSettings->m_nDifficulty;
        float fTableVal = 0.0f;
        C2DARegistry* pReg = g_p2DAManager->m_pRegistry;
        pReg->GetTable(0x5d)->GetFloat(nDiff, 0xa, &fTableVal);
        float fResult = fTableVal * fMult;
        if (!(fResult > 0.0f)) {
            fResult = 0.0f;
        }
        pCreature->m_nBlockTimer = (int)fResult;
        if (nAction == 0x6f) {
            pCombat->SetTimer(-1.0f);
        } else {
            req.m_nStyle = nStyle;
            req.m_nActionID = nAction;
            req.m_nSubMode = (uint8_t)pCreature->GetActiveStyleSubMode();
            req.m_nPriority = 0xc;
            pCombat->QueueAction(&req, 0);
        }
        pAI->m_nState = 5;
        break;
    }

    case 3:
        if (pAI->m_nField10 != 0) {
            int nMaxHP = (int)pCreature->GetMaxHitPoints();
            int nCurHP = pCreature->GetCurrentHitPoints();
            int nHealAmt = (int)GetTopStep()->m_fValue;
            if (nCurHP < nMaxHP) {
                if (nHealAmt > nMaxHP - nCurHP) {
                    nHealAmt = nMaxHP - nCurHP;
                }
                float fHeal = (float)nHealAmt;
                float fChiCost = fHeal * pCreature->GetStats()->m_fHealChiRate;
                if (nHealAmt > 1 && (float)pCreature->GetCurrentChi() > fChiCost) {
                    pCreature->ApplyHealEffect(5, 1, -1, 2.0f);
                    float fRatePct = pCreature->GetStats()->m_fHealRatePct;
                    float fPerSec = (float)pCreature->GetMaxHitPoints() * (fRatePct * 0.01f);
                    float fTicks = (1.0f / fPerSec) / g_pAppManager->m_fTickTime * fHeal;
                    pCreature->m_nHealTimer = (int)fTicks;
                    pAI->m_nState = 2;
                }
            }
        }
        break;

    case 5: {
        int nStyleID = GetTopStep()->m_nParam;
        if (pAI->CanSwitchStyle(nStyleID)) {
            g_pAppManager->m_pStyleSubsystem->m_pStyleMgr->SwitchStyle(GetTopStep()->m_nParam, pCreature);
            m_bFlag0C = 1;
            m_nField10 = 0;
            pAI->m_nField150 = 0;
            int nSwitchStyle = GetTopStep()->m_nParam;
            m_bHasPendingAction = StartStyleSwitch(pCreature, nSwitchStyle);
        }
        pAI->m_nState = 0;
        break;
    }
    }

    if (GetTopStep()->m_nType == 5) {
        float fRem = GetTopStep()->m_fValue - 1.0f;
        if (fRem >= 1.0f) {
            GetTopStep()->m_fValue = fRem;
        } else {
            RemoveStep(m_nCount - 1);
        }
    } else {
        RemoveStep(m_nCount - 1);
    }

    if (m_nCount > 0xa) {
        TrimQueue();
    }
}
