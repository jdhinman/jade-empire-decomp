// Function: je_game_00481a20
// Address:  0x00481a20 (115 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:05:57.540Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00481a20
/*
 * Notes:
 * Subsystem: BioWare Aurora NWScript Virtual Machine Commands / Creature State Query (BioWare_GameLogic.cpp).
 * Role: CVirtualMachineCommands::ExecuteCommandGetCreatureState(int nCommandId, int nNumParams) implements an NWScript command that pops a target object ID from the VM stack, resolves the creature actor, queries its integer state via 0x47a0e0, and pushes the result onto the VM stack.
 * 
 * Parameters & Key Struct Offsets:
 * - g_pAppManager (0x76c924): CAppManager*; offset +0x9c holds CVirtualMachine*, +0xa0 holds CGameEngine*.
 * - CVirtualMachine: StackPopObject(unsigned long*) (0x694ca0), StackPushInteger(int) (0x694940).
 * - CGameEngine::GetCreatureById(const unsigned long*) (0x4611b0): resolves a creature actor pointer by object ID.
 * - CCreatureActor::GetCombatStateValue() (0x47a0e0): returns an integer state value for the creature.
 * - nCommandId, nNumParams: standard NWScript command dispatch signature (unused, cleaned via ret 8).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes nResult = 0 and pops nObjectId via pVM->StackPopObject(&nObjectId); returns -100 on pop failure.
 * 2. Copies nObjectId into nLookupId and resolves pActor = g_pAppManager->GetGameEngine()->GetCreatureById(&nLookupId).
 * 3. If pActor is non-NULL, sets nResult = pActor->GetCombatStateValue().
 * 4. Pushes nResult via pVM->StackPushInteger(nResult) and returns 0 on success or -99 on push failure.
 * 
 * Edge Cases & Modding Notes:
 * - Returns 0 cleanly to NWScript when passed OBJECT_INVALID or a non-creature object.
 * - Compiler codegen: using inline CAppManager getters and standard -100/-99 error returns emits EDI=pVM, ESI=nResult, and branchless -99/0 conversion across all 40 instructions verbatim.
 */

class CCreatureActor {
public:
    int GetCombatStateValue();
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned long* pOutObjectId);
    int StackPushInteger(int nValue);
};

class CGameEngine {
public:
    CCreatureActor* GetCreatureById(const unsigned long* pObjectId);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameEngine* m_pGameEngine;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CGameEngine* GetGameEngine() { return m_pGameEngine; }
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCommands {
public:
    int ExecuteCommandGetCreatureState(int nCommandId, int nNumParams);
};

int CVirtualMachineCommands::ExecuteCommandGetCreatureState(int nCommandId, int nNumParams) {
    CVirtualMachine* pVM = g_pAppManager->GetVirtualMachine();
    unsigned long nObjectId;
    int nResult = 0;

    if (!pVM->StackPopObject(&nObjectId)) {
        return -100;
    }

    unsigned long nLookupId = nObjectId;
    CCreatureActor* pActor = g_pAppManager->GetGameEngine()->GetCreatureById(&nLookupId);
    if (pActor != 0) {
        nResult = pActor->GetCombatStateValue();
    }

    if (!pVM->StackPushInteger(nResult)) {
        return -99;
    }
    return 0;
}
