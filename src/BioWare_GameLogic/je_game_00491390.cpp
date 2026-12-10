// Function: je_game_00491390
// Address:  0x00491390 (117 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:12:57.043Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00491390
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandClearObjectState (0x00491390, 117 B) in BioWare_GameLogic.cpp implements an NWScript VM command that pops a target object ID from the script stack, resolves either an actor object or the active module object, and invokes its state-clearing method (0x004bf130).
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CVirtualMachineCommands* handler instance.
 * - nCommandId (int, [esp+4]), nNumParams (int, [esp+8]): standard VM command dispatch parameters.
 * - g_pAppManager (0x0076c924): +0x9c CVirtualMachine* (StackPopObject at 0x00694ca0); +0xa0 CGameEngine* (GetActorById at 0x004611b0, GetActiveModule at 0x00424700).
 * - CGameObject: +0x08 unsigned long m_nObjectId; ClearState() at 0x004bf130.
 * 
 * Algorithm & Side Effects:
 * - Pops an object ID from the VM stack; returns -100 (0xffffff9c) immediately on underflow.
 * - Copies nObjectId into a lookup local and queries pEngine->GetActorById(&nLookupId).
 * - If no actor matches, checks whether pEngine->GetActiveModule()->m_nObjectId == nObjectId and falls back to the active module object if so.
 * - If a non-NULL target was resolved, calls pTarget->ClearState() (0x004bf130). Always returns 0 after a successful pop.
 * 
 * Compiler Codegen & Modding Notes:
 * - Copying nLookupId = nObjectId before loading pEngine = g_pAppManager->GetGameEngine() aligns MSVC 7.1's eax/ecx register assignment at insns 11–15 and matches all 37 instructions byte-for-byte.
 * - Modders inspecting NWScript commands that target either creatures or the active module can use this dual-lookup pattern to verify module-ID fallback behavior.
 */

class CVirtualMachine {
public:
    int StackPopObject(unsigned long* pOutId);
};

class CGameObject {
public:
    unsigned char m_pad00[0x8];
    unsigned long m_nObjectId;

    void ClearState();
};

class CGameEngine {
public:
    CGameObject* GetActorById(const unsigned long* pObjectId);
    CGameObject* GetActiveModule();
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
    int ExecuteCommandClearObjectState(int nCommandId, int nNumParams);
};

int CVirtualMachineCommands::ExecuteCommandClearObjectState(int nCommandId, int nNumParams) {
    unsigned long nObjectId;
    if (!g_pAppManager->GetVirtualMachine()->StackPopObject(&nObjectId)) {
        return -100;
    }

    unsigned long nLookupId = nObjectId;
    CGameEngine* pEngine = g_pAppManager->GetGameEngine();
    CGameObject* pTarget = pEngine->GetActorById(&nLookupId);
    if (pTarget == 0 && pEngine->GetActiveModule()->m_nObjectId == nObjectId) {
        pTarget = pEngine->GetActiveModule();
    }
    if (pTarget != 0) {
        pTarget->ClearState();
    }
    return 0;
}
