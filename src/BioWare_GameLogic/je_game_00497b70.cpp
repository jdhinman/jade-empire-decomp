// Function: je_game_00497b70
// Address:  0x00497b70 (122 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T19:01:59.420Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00497b70
/*
 * Notes:
 * CScriptCommands::ExecuteResetCreatureSubState (VA 0x00497b70, 122 B, BioWare_GameLogic.cpp / NWScript command dispatcher) pops a target creature object ID from the scripting VM, resets the creature's embedded sub-state component at +0x58c when found, and pushes a boolean success flag onto the script stack.
 * 
 * Parameters & Layout:
 * - this (ECX): CScriptCommands* command dispatcher.
 * - nCmd (int, [esp+0x4]), nArgs (int, [esp+0x8]): standard NWScript handler signature.
 * - Globals & Structs:
 *   - g_pGameEngine (0x76c924): +0x9c CScriptVM*, +0xa0 CWorldManager*.
 *   - CGameCreature: +0x58c embedded CCreatureSubState (ResetState at VA 0x0046f550).
 * - Returns: 0 on success, -100 (0xffffff9c) on stack pop failure, -99 (0xffffff9d) on push failure.
 * 
 * Algorithm & Side Effects:
 * 1. Retrieves CScriptVM* from g_pGameEngine->GetScriptVM() and pops an object ID via PopObjectId (VA 0x00694ca0), returning -100 on underflow.
 * 2. Wraps the popped ID in CObjectId and resolves the creature via CWorldManager::GetCreatureById (VA 0x004611b0).
 * 3. If the creature exists, invokes m_subState.ResetState() (VA 0x0046f550) and sets nResult = 1; otherwise leaves nResult = 0.
 * 4. Pushes nResult via CScriptVM::PushInt (VA 0x00694940) and converts the boolean status branchlessly (neg/sbb/and 0x63/add -99) to 0 or -99.
 * 
 * Modding & Codegen Notes:
 * Scripts calling this built-in receive 1 when the target resolves to an active creature and 0 for invalid/non-creature object IDs. Passing CObjectId via local struct copy reproduces the exact [esp+0x8] -> [esp+0xc] transfer and eax/edx scheduling.
 */

struct CObjectId {
    unsigned int m_nId;
};

struct CCreatureSubState {
    void ResetState();
};

class CGameCreature {
public:
    unsigned char m_pad00[0x58c];
    CCreatureSubState m_subState;     // +0x58c
};

class CScriptVM {
public:
    int PopObjectId(unsigned int* pOutId);
    int PushInt(int nValue);
};

class CWorldManager {
public:
    CGameCreature* GetCreatureById(const CObjectId* pId);
};

class CGameEngine {
public:
    unsigned char m_pad00[0x9c];
    CScriptVM* m_pScriptVM;           // +0x9c
    CWorldManager* m_pWorld;          // +0xa0

    CScriptVM* GetScriptVM() { return m_pScriptVM; }
    CWorldManager* GetWorld() { return m_pWorld; }
};

extern CGameEngine* g_pGameEngine;

class CScriptCommands {
public:
    int ExecuteResetCreatureSubState(int nCmd, int nArgs);
};

int CScriptCommands::ExecuteResetCreatureSubState(int nCmd, int nArgs) {
    CScriptVM* pVM = g_pGameEngine->GetScriptVM();
    unsigned int nObjId;
    int nResult = 0;
    if (!pVM->PopObjectId(&nObjId)) {
        return -100;
    }
    CObjectId id;
    id.m_nId = nObjId;
    CGameCreature* pCreature = g_pGameEngine->GetWorld()->GetCreatureById(&id);
    if (pCreature != 0) {
        pCreature->m_subState.ResetState();
        nResult = 1;
    }
    return pVM->PushInt(nResult) ? 0 : -99;
}
