// Function: je_crt_0049cde0
// Address:  0x0049cde0 (678 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:36:03.969Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0049cde0
/*
 * Notes:
 * CScriptCommandImplementer::ExecuteCommandStartChoreoAttack implements an NWScript virtual machine command handler that starts a choreographed combat sequence between an attacker and target creature using parameters popped from the script stack and 2DA table `0x1a` (678 bytes, __thiscall with `this` in ECX, 2 stack parameters cleaned via `ret 0x8`).
 * 
 * Key Subsystem & Parameters:
 * - Pops 8 parameters from `g_pGameEngine->m_pVM` (`+0x9c`): two object IDs (`oidAttacker`, `oidTarget`), four integers (`nArg3..nArg6`), one float (`fArg7`), and a 2DA row index (`nRowIndex`). Any stack pop failure immediately returns VM error `-100` (`0xffffff9c`).
 * - Resolves `pAttacker` and `pTarget` through `g_pGameEngine->GetObjectManager()->GetCreatureById(CObjectId(...))`.
 * - If `pAttacker` is non-null and not incapacitated (`0x40ee80`):
 *   - Saves `nExistingChoreo = pAttacker->m_nActiveChoreoId` (`+0x664`) and calls `pAttacker->m_pAIState->ClearStateForAction()` (`+0x620`).
 *   - If `nExistingChoreo != -1`, interrupts combat (`m_pCombatAI` at `+0x358`), sets cooldown to `-1.0f` (`0xbf800000`), and ends the existing choreo via `EndChoreo(nExistingChoreo, 1, 0)`. Otherwise, if `IsAttacking()`, interrupts combat and sets cooldown to `-1.0f`.
 *   - Queries columns 1 and 2 of row `nRowIndex` from 2DA table `0x1a` via `g_pTwoDAManager->GetCache()->GetTable(0x1a)->GetIntEntry(...)`, defaulting both to `1`.
 *   - Registers the new entry via `g_pGameEngine->GetRules()->GetChoreoMgr()->AddEntry(pAttacker, pTarget, nArg3, nArg4, nArg5, nArg6, fArg7, nCol1Val, nCol2Val)`.
 *   - Stamps entry 0's `m_nStartTime` (`+0x30`, 64-bit) with `g_pExoBase->GetTimer()->GetTimestamp()`.
 *   - Computes `nLastIndex = m_nEntryCount - 1`, optionally calls `NotifyReplaced(2, GetEntry(nLastIndex))` if replacing an active choreo, and activates `nLastIndex` with flag `1`.
 * - Pushes `0` via `pVM->StackPushInteger(0)`, returning `0` on success or `-99` (`0xffffff9d`) on stack overflow.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Ob2 /Oy) uses a 48-byte stack frame (`sub esp, 0x30`) covering all 8 popped variables, two `CObjectId` temporaries, `nCol1Val`/`nCol2Val`, and spilled `pVM`; shrink-wraps `push esi; push edi` past the pop guards; and lowers `StackPushInteger(0) ? 0 : -99` into branchless `neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d`.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;
    CObjectId(uint32_t nId) : m_nId(nId) {}
};

struct CExoTimer {
    uint64_t GetTimestamp();
};

struct CExoBase {
    uint32_t m_nField0;
    CExoTimer* m_pTimer;             // 0x04
    CExoTimer* GetTimer() { return m_pTimer; }
};

extern CExoBase* g_pExoBase;

struct CTwoDATable {
    int32_t GetIntEntry(int32_t nRow, int32_t nCol, int32_t* pOutValue);
};

struct CTwoDACache {
    CTwoDATable* GetTable(int32_t nTableId);
};

struct CTwoDAManager {
    CTwoDACache* m_pCache;           // 0x00
    CTwoDACache* GetCache() { return m_pCache; }
};

extern CTwoDAManager* g_pTwoDAManager;

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* pOutId);
    int32_t StackPopInteger(int32_t* pOutValue);
    int32_t StackPopFloat(float* pOutValue);
    int32_t StackPushInteger(int32_t nValue);
};

struct CCreatureAIState {
    void ClearStateForAction();
};

struct CCombatAI {
    int32_t IsAttacking();
    void InterruptCurrent();
    void SetCooldown(float fDuration);
};

struct CCreatureObj {
    uint8_t m_pad000[0x358];
    CCombatAI* m_pCombatAI;          // 0x358
    uint8_t m_pad35c[0x2c4];
    CCreatureAIState* m_pAIState;    // 0x620
    uint8_t m_pad624[0x40];
    int32_t m_nActiveChoreoId;       // 0x664

    int32_t IsIncapacitated();
};

struct CObjectManager {
    CCreatureObj* GetCreatureById(const CObjectId& oid);
};

struct CChoreoEntry {
    uint8_t m_pad00[0x30];
    uint64_t m_nStartTime;           // 0x30
};

struct CChoreoManager {
    int32_t m_nEntryCount;           // 0x00

    void EndChoreo(int32_t nChoreoId, int32_t bFlagA, int32_t bFlagB);
    void AddEntry(CCreatureObj* pAttacker, CCreatureObj* pTarget, int32_t nArg3, int32_t nArg4, int32_t nArg5, int32_t nArg6, float fArg7, int32_t nCol1, int32_t nCol2);
    CChoreoEntry* GetEntry(int32_t nIndex);
    void NotifyReplaced(int32_t nCode, CChoreoEntry* pEntry);
    void ActivateEntry(int32_t nIndex, int32_t bFlag);
};

struct CRulesManager {
    uint8_t m_pad00[0x14];
    CChoreoManager* m_pChoreoMgr;    // 0x14
    CChoreoManager* GetChoreoMgr() { return m_pChoreoMgr; }
};

struct CGameEngine {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVM;          // 0x9c
    CObjectManager* m_pObjectManager; // 0xa0
    uint8_t m_padA4[0x8];
    CRulesManager* m_pRules;         // 0xac
    CObjectManager* GetObjectManager() { return m_pObjectManager; }
    CRulesManager* GetRules() { return m_pRules; }
};

extern CGameEngine* g_pGameEngine;

struct CScriptCommandImplementer {
    int32_t ExecuteCommandStartChoreoAttack(int32_t nCommandId, int32_t nNumParams);
};

int32_t CScriptCommandImplementer::ExecuteCommandStartChoreoAttack(int32_t nCommandId, int32_t nNumParams) {
    CVirtualMachine* pVM = g_pGameEngine->m_pVM;
    uint32_t oidAttacker;
    uint32_t oidTarget;
    int32_t nArg3;
    int32_t nArg4;
    int32_t nArg5;
    int32_t nArg6;
    float fArg7;
    int32_t nRowIndex;

    if (!pVM->StackPopObject(&oidAttacker) ||
        !pVM->StackPopObject(&oidTarget) ||
        !pVM->StackPopInteger(&nArg3) ||
        !pVM->StackPopInteger(&nArg4) ||
        !pVM->StackPopInteger(&nArg5) ||
        !pVM->StackPopInteger(&nArg6) ||
        !pVM->StackPopFloat(&fArg7) ||
        !pVM->StackPopInteger(&nRowIndex))
    {
        return -100;
    }

    CCreatureObj* pAttacker = g_pGameEngine->GetObjectManager()->GetCreatureById(CObjectId(oidAttacker));
    CCreatureObj* pTarget = g_pGameEngine->GetObjectManager()->GetCreatureById(CObjectId(oidTarget));

    if (pAttacker != NULL && !pAttacker->IsIncapacitated()) {
        int32_t nExistingChoreo = pAttacker->m_nActiveChoreoId;
        pAttacker->m_pAIState->ClearStateForAction();

        if (nExistingChoreo != -1) {
            pAttacker->m_pCombatAI->InterruptCurrent();
            pAttacker->m_pCombatAI->SetCooldown(-1.0f);
            g_pGameEngine->m_pRules->m_pChoreoMgr->EndChoreo(nExistingChoreo, 1, 0);
        } else if (pAttacker->m_pCombatAI->IsAttacking()) {
            pAttacker->m_pCombatAI->InterruptCurrent();
            pAttacker->m_pCombatAI->SetCooldown(-1.0f);
        }

        int32_t nCol1Val = 1;
        int32_t nCol2Val = 1;
        g_pTwoDAManager->GetCache()->GetTable(0x1a)->GetIntEntry(nRowIndex, 1, &nCol1Val);
        g_pTwoDAManager->GetCache()->GetTable(0x1a)->GetIntEntry(nRowIndex, 2, &nCol2Val);

        g_pGameEngine->GetRules()->GetChoreoMgr()->AddEntry(
            pAttacker, pTarget, nArg3, nArg4, nArg5, nArg6, fArg7, nCol1Val, nCol2Val);

        uint64_t nNow = g_pExoBase->GetTimer()->GetTimestamp();
        g_pGameEngine->GetRules()->GetChoreoMgr()->GetEntry(0)->m_nStartTime = nNow;

        int32_t nLastIndex = g_pGameEngine->GetRules()->GetChoreoMgr()->m_nEntryCount - 1;
        if (nExistingChoreo != -1) {
            g_pGameEngine->GetRules()->GetChoreoMgr()->NotifyReplaced(
                2, g_pGameEngine->GetRules()->GetChoreoMgr()->GetEntry(nLastIndex));
        }
        g_pGameEngine->GetRules()->GetChoreoMgr()->ActivateEntry(nLastIndex, 1);
    }

    if (!pVM->StackPushInteger(0)) {
        return -99;
    }
    return 0;
}
