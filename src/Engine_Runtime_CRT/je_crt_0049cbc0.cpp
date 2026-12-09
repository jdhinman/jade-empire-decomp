// Function: je_crt_0049cbc0
// Address:  0x0049cbc0 (537 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:36:45.414Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0049cbc0
/*
 * Notes:
 * CScriptCommandImplementer::ExecuteCommandQueueChoreoAttack implements an NWScript virtual machine command handler that appends a choreographed combat sequence between an attacker and target creature, immediately starting it if it is the sole entry in the queue (537 bytes, __thiscall with `this` in ECX, 2 stack parameters cleaned via `ret 0x8`).
 * 
 * Key Subsystem & Parameters:
 * - Pops 8 parameters from `g_pGameEngine->m_pVM` (`+0x9c`): two object IDs (`oidAttacker`, `oidTarget`), four integers (`nArg3..nArg6`), one float (`fArg7`), and a 2DA row index (`nRowIndex`). Any pop failure returns VM error `-100` (`0xffffff9c`).
 * - Resolves `pAttacker` and `pTarget` via `g_pGameEngine->GetObjectManager()->GetCreatureById(CObjectId(...))`.
 * - If `pAttacker` is non-null and not incapacitated (`0x40ee80`):
 *   - Looks up columns 1 and 2 of row `nRowIndex` from 2DA table `0x1a` via `g_pTwoDAManager->GetCache()->GetTable(0x1a)->GetIntEntry(...)`, defaulting both to `1`.
 *   - Appends the choreo entry via `g_pGameEngine->GetRules()->GetChoreoMgr()->AddEntry(pAttacker, pTarget, nArg3, nArg4, nArg5, nArg6, fArg7, nCol1Val, nCol2Val)`.
 *   - If `m_nEntryCount == 1` (the newly queued entry is first in the queue), calls `PrepareFirstEntry()` (`0x451af0`), stamps entry 0's `m_nStartTime` (`+0x30`, 64-bit) with `g_pExoBase->GetTimer()->GetTimestamp()`, and activates entry 0 with flag `1`.
 * - Pushes `0` via `pVM->StackPushInteger(0)`, returning `0` on success or `-99` (`0xffffff9d`) on stack overflow.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Ob2 /Oy) uses a 40-byte stack frame (`sub esp, 0x28`), keeps `pVM` in `ebp` across the entire function without spilling (since no `nExistingChoreo` register is needed, unlike sister function `ExecuteCommandStartChoreoAttack`), shrink-wraps `push esi; push edi`, and lowers `StackPushInteger(0) ? 0 : -99` into `neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d`.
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

struct CCreatureObj {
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

    void AddEntry(CCreatureObj* pAttacker, CCreatureObj* pTarget, int32_t nArg3, int32_t nArg4, int32_t nArg5, int32_t nArg6, float fArg7, int32_t nCol1, int32_t nCol2);
    void PrepareFirstEntry();
    CChoreoEntry* GetEntry(int32_t nIndex);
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
    int32_t ExecuteCommandQueueChoreoAttack(int32_t nCommandId, int32_t nNumParams);
};

int32_t CScriptCommandImplementer::ExecuteCommandQueueChoreoAttack(int32_t nCommandId, int32_t nNumParams) {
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
        int32_t nCol1Val = 1;
        int32_t nCol2Val = 1;
        g_pTwoDAManager->GetCache()->GetTable(0x1a)->GetIntEntry(nRowIndex, 1, &nCol1Val);
        g_pTwoDAManager->GetCache()->GetTable(0x1a)->GetIntEntry(nRowIndex, 2, &nCol2Val);

        g_pGameEngine->GetRules()->GetChoreoMgr()->AddEntry(
            pAttacker, pTarget, nArg3, nArg4, nArg5, nArg6, fArg7, nCol1Val, nCol2Val);

        if (g_pGameEngine->GetRules()->GetChoreoMgr()->m_nEntryCount == 1) {
            g_pGameEngine->GetRules()->GetChoreoMgr()->PrepareFirstEntry();
            uint64_t nNow = g_pExoBase->GetTimer()->GetTimestamp();
            g_pGameEngine->GetRules()->GetChoreoMgr()->GetEntry(0)->m_nStartTime = nNow;
            g_pGameEngine->GetRules()->GetChoreoMgr()->ActivateEntry(0, 1);
        }
    }

    if (!pVM->StackPushInteger(0)) {
        return -99;
    }
    return 0;
}
