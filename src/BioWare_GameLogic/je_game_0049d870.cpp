// Function: je_game_0049d870
// Address:  0x0049d870 (215 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:32:38.397Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049d870
/*
 * Notes:
 * Implements an NWScript virtual machine command handler that queries a creature's total skill/style rank including active effect modifiers (`CNWVirtualMachineCommands::ExecuteCommandGetSkillRank`, `BioWare_GameLogic.cpp`, `__thiscall`, `ret 0x8`).
 * 
 * Parameters (`__thiscall`):
 * - `this` (`ECX`), `nCommandId`, `nParameters`: standard NWScript VM handler signature (unused).
 * - VM stack inputs popped in order: target `CObjectID oidTarget` (`StackPopObject`, `0x00694ca0`), then `int nSkillId` (`StackPopInteger`, `0x006948f0`).
 * 
 * Key structs & globals:
 * - `g_pAppManager` (`0x0076c924`): holds `CVirtualMachine*` at `+0x9c` and `CGameState*` at `+0xa0`.
 * - `CGameCreature`: virtual slot 10 (`+0x28`) returns `CCreatureEffects*`; virtual slot 30 (`+0x78`) returns `CCreatureStats*`.
 * - `CSkillEntry`: holds `uint8_t m_nRank` at `+0x03`.
 * 
 * Algorithm & side effects:
 * 1. Initializes `nResult = 0`, caches `pVM = g_pAppManager->m_pVirtualMachine` in `EBX`, and pops `oidTarget` and `nSkillId` from the VM stack; returns `-100` (`0xffffff9c`) on underflow.
 * 2. Resolves `pCreature` via `g_pAppManager->m_pGameState->GetCreatureByIdRef(oidCopy)` (`0x00461950`).
 * 3. If `pCreature` is valid:
 *    - Looks up `nSkillId` via `pCreature->GetStats()->FindSkill(nSkillId, &nEntryIndex)` (`0x004e1d70`). If found, reads `m_nRank` from `GetSkillEntry(nEntryIndex)` (`0x0049c8f0`) with zero extension (`movzx`); otherwise sets `nResult = -1`.
 *    - If `pCreature->GetEffects()` is non-null, adds `GetSkillModifier(nSkillId)` (`0x004eb700`) to `nResult`.
 * 4. Pushes `nResult` via `StackPushInteger` (`0x00694940`) and returns `0` on success or `-99` (`0xffffff9d`) on overflow.
 * 
 * Compiler codegen notes:
 * - Copying `oidTarget` into local `oidCopy` before caching `CGameState* pState = g_pAppManager->m_pGameState;` aligns both the 16-byte stack frame (`nSkillId`, `oidTarget`, `oidCopy`, `nEntryIndex`) and the `ECX`/`EDX` scratch register assignment around `GetCreatureByIdRef`.
 */

struct CObjectID {
    uint32_t m_nID;
};

struct CSkillEntry {
    uint8_t m_aPad00[3];
    uint8_t m_nRank; // +0x03
};

struct CCreatureStats {
    int FindSkill(int nSkillId, int* pOutIndex);
    CSkillEntry* GetSkillEntry(int nIndex);
};

struct CCreatureEffects {
    int GetSkillModifier(int nSkillId);
};

struct CGameCreature {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09();
    virtual CCreatureEffects* GetEffects(); // +0x28 (slot 10)
    virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18();
    virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22();
    virtual void V23(); virtual void V24(); virtual void V25(); virtual void V26();
    virtual void V27(); virtual void V28(); virtual void V29();
    virtual CCreatureStats* GetStats();     // +0x78 (slot 30)
};

struct CGameState {
    CGameCreature* GetCreatureByIdRef(const CObjectID& oid);
    CGameCreature* GetCreature(CObjectID oid) {
        return GetCreatureByIdRef(oid);
    }
};

struct CVirtualMachine {
    int StackPopObject(CObjectID* pOutId);
    int StackPopInteger(int* pOutVal);
    int StackPushInteger(int nVal);
};

struct CExoApp {
    uint8_t m_aPad00[0x9c];
    CVirtualMachine* m_pVirtualMachine; // +0x9c
    CGameState* m_pGameState;           // +0xa0
};

extern CExoApp* g_pAppManager;

struct CNWVirtualMachineCommands {
    int ExecuteCommandGetSkillRank(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetSkillRank(int nCommandId, int nParameters)
{
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nResult = 0;
    int nEntryIndex;
    CObjectID oidTarget;
    int nSkillId;

    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nSkillId)) {
        return -100;
    }

    CObjectID oidCopy = oidTarget;
    CGameState* pState = g_pAppManager->m_pGameState;
    CGameCreature* pCreature = pState->GetCreatureByIdRef(oidCopy);
    if (pCreature) {
        if (pCreature->GetStats()->FindSkill(nSkillId, &nEntryIndex)) {
            nResult = pCreature->GetStats()->GetSkillEntry(nEntryIndex)->m_nRank;
        } else {
            nResult = -1;
        }

        if (pCreature->GetEffects()) {
            nResult += pCreature->GetEffects()->GetSkillModifier(nSkillId);
        }
    }

    if (!pVM->StackPushInteger(nResult)) {
        return -99;
    }
    return 0;
}
