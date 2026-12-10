// Function: je_game_0049a3e0
// Address:  0x0049a3e0 (405 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:55:47.909Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049a3e0
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandSetCameraMode (0x0049a3e0, 405 B) in BioWare_GameLogic.cpp implements an NWScript VM command handler (including command ID 0x156) that pops 5 to 9 parameters from the script stack, forwards them to the active module's camera system, and optionally pushes an integer return value.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CVirtualMachineCommands* handler instance.
 * - nCommandId (int, [esp+4]): NWScript opcode ID (0x156 pushes integer return value onto the VM stack).
 * - nNumParams (int, [esp+8] -> ESI): argument count passed by the script (5 mandatory, plus optional pairs/singles at >=7, >=8, ==9).
 * - g_pAppManager (0x0076c924): +0x9c CVirtualMachine* (StackPopInteger 0x006948f0, StackPopFloat 0x00694970, StackPopObject 0x00694ca0, StackPushInteger 0x00694940); +0xa0 CGameEngine* (+0x1ec m_nActiveModuleCount, GetCameraSystem 0x004248e0 -> StartScriptedCamera 0x0041c4f0).
 * 
 * Algorithm & Side Effects:
 * - Initializes two optional CObjectId locals (idArg6, idArg7) to g_dwInvalidObjectId (0x006e832c = 0xffffffff).
 * - Pops five mandatory parameters (3 ints, 1 float, 1 int), then conditionally pops 2 object IDs if nNumParams >= 7, an int (default 0) if nNumParams >= 8, and a final int (default 0) if nNumParams == 9; any pop failure returns -100 (0xffffff9c, VM stack underflow).
 * - If g_pAppManager->GetGameEngine()->m_nActiveModuleCount > 0, invokes StartScriptedCamera(nArg1, nArg2, nArg3, fArg4, nArg5 != 0, idArg6, idArg7, nArg8, nArg9) and captures its integer return value (else 0).
 * - If nCommandId == 0x156, pushes the result via StackPushInteger (returning -99 / 0xffffff9d on push failure); returns 0 on success.
 * 
 * Compiler Codegen & Modding Notes:
 * - Combining the five mandatory pops with || and defining CObjectId with a copy constructor reproduces the exact 0x24-byte stack frame, value-passed CObjectId pushes, and tail-placed -100 epilogue across all 127 instructions.
 * - Modders scripting custom camera transitions in NWScript can inspect exact default values (INVALID_OBJECT_ID, 0, 0) for optional arguments 6–9 here.
 */

extern unsigned long g_dwInvalidObjectId;

struct CObjectId {
    unsigned long m_nId;

    CObjectId() : m_nId(g_dwInvalidObjectId) {}
    CObjectId(const CObjectId& other) : m_nId(other.m_nId) {}
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pOut);
    int StackPopFloat(float* pOut);
    int StackPopObject(CObjectId* pOut);
    int StackPushInteger(int nVal);
};

class CCameraSystem {
public:
    int StartScriptedCamera(int nArg1, int nArg2, int nArg3, float fArg4, int bArg5, CObjectId idArg6, CObjectId idArg7, int nArg8, int nArg9);
};

class CGameEngine {
public:
    unsigned char m_pad00[0x1ec];
    unsigned int m_nActiveModuleCount;

    CCameraSystem* GetCameraSystem();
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
    int ExecuteCommandSetCameraMode(int nCommandId, int nNumParams);
};

int CVirtualMachineCommands::ExecuteCommandSetCameraMode(int nCommandId, int nNumParams) {
    int nArg1;
    int nArg2;
    int nArg3;
    float fArg4;
    int nArg5;
    CObjectId idArg6;
    CObjectId idArg7;

    CVirtualMachine* pVM = g_pAppManager->GetVirtualMachine();
    if (!pVM->StackPopInteger(&nArg1) ||
        !pVM->StackPopInteger(&nArg2) ||
        !pVM->StackPopInteger(&nArg3) ||
        !pVM->StackPopFloat(&fArg4) ||
        !pVM->StackPopInteger(&nArg5)) {
        return -100;
    }

    if (nNumParams >= 7) {
        if (!pVM->StackPopObject(&idArg6) || !pVM->StackPopObject(&idArg7)) {
            return -100;
        }
    }

    int nArg8 = 0;
    if (nNumParams >= 8) {
        if (!pVM->StackPopInteger(&nArg8)) {
            return -100;
        }
    }

    int nArg9 = 0;
    if (nNumParams == 9 && !pVM->StackPopInteger(&nArg9)) {
        return -100;
    }

    int nResult = 0;
    if (g_pAppManager->GetGameEngine()->m_nActiveModuleCount > 0) {
        nResult = g_pAppManager->GetGameEngine()->GetCameraSystem()->StartScriptedCamera(
            nArg1, nArg2, nArg3, fArg4, (nArg5 != 0) ? 1 : 0, idArg6, idArg7, nArg8, nArg9);
    }

    if (nCommandId == 0x156 && !pVM->StackPushInteger(nResult)) {
        return -99;
    }

    return 0;
}
