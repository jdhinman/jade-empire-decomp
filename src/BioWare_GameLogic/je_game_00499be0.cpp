// Function: je_game_00499be0
// Address:  0x00499be0 (297 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:46:50.843Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00499be0
/*
 * Notes:
 * CScriptCommands::ExecuteCommandSetCameraZoom (BioWare_GameLogic.cpp, 0x00499be0, 297 bytes) implements a variadic scripting VM command (accepting 2, 3, or 4 parameters) that configures camera zoom/focus on a target object via the active module's camera controller.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CScriptCommands* command dispatcher.
 * - nCommandId (int32_t): VM opcode (unused).
 * - nNumArgs (int32_t): number of arguments pushed on the VM stack (2 = oidTarget, fZoom; 3 = oidTarget, fZoom, nParam3; 4+ = oidTarget, fZoom, nParam3, nParam4).
 * - g_pAppManager->m_pVM (+0x9C): provides StackPopObject, StackPopFloat, and StackPopInteger.
 * - g_pAppManager->GetModule() (+0xA0): CClientModule* with m_nActiveAreas (+0x1EC, uint32_t) and GetCameraController() -> CCameraController::ApplyZoom(CObjectId, float, int32_t, int32_t).
 * 
 * Algorithm & Side Effects:
 * Initializes fZoom = 0.0f, nParam3 = 0, nParam4 = 0. Pops 2, 3, or 4 arguments from the VM stack depending on nNumArgs, returning -100 immediately if any stack pop fails. When m_nActiveAreas > 0 and oidTarget != g_oidInvalid, invokes g_pAppManager->GetModule()->GetCameraController()->ApplyZoom(CObjectId(oidTarget), fZoom, nParam3, nParam4). Always returns 0 after argument validation succeeds.
 * 
 * Compiler Codegen Notes:
 * Using inline CAppManager::GetModule() aligns the scratch register round-robin phase (eax/edx/ecx) from L70 through the ApplyZoom argument setup, and defining CObjectId with a copy constructor reproduces the exact push ecx / mov eax, esp / mov [eax], ecx argument copy across all 94 instructions.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;

    CObjectId() {}
    CObjectId(uint32_t nId) : m_nId(nId) {}
    CObjectId(const CObjectId& other) : m_nId(other.m_nId) {}
};

class CCameraController {
public:
    void ApplyZoom(CObjectId oidTarget, float fZoom, int32_t nParam3, int32_t nParam4);
};

class CClientModule {
public:
    uint8_t m_pad00[0x1EC];
    uint32_t m_nActiveAreas;

    CCameraController* GetCameraController();
};

class CVirtualMachine {
public:
    int32_t StackPopInteger(int32_t* pOutVal);
    int32_t StackPopFloat(float* pOutVal);
    int32_t StackPopObject(uint32_t* pOutOid);
};

class CAppManager {
public:
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVM;
    CClientModule* m_pModule;

    CClientModule* GetModule() { return m_pModule; }
};

extern CAppManager* g_pAppManager;
extern uint32_t g_oidInvalid;

class CScriptCommands {
public:
    int32_t ExecuteCommandSetCameraZoom(int32_t nCommandId, int32_t nNumArgs);
};

int32_t CScriptCommands::ExecuteCommandSetCameraZoom(int32_t nCommandId, int32_t nNumArgs) {
    float fZoom = 0.0f;
    int32_t nParam3 = 0;
    int32_t nParam4 = 0;
    uint32_t oidTarget;

    CVirtualMachine* pVM = g_pAppManager->m_pVM;
    if (nNumArgs == 2) {
        if (!pVM->StackPopObject(&oidTarget) || !pVM->StackPopFloat(&fZoom)) {
            return -100;
        }
        nParam3 = 0;
    } else if (nNumArgs == 3) {
        if (!pVM->StackPopObject(&oidTarget) || !pVM->StackPopFloat(&fZoom) || !pVM->StackPopInteger(&nParam3)) {
            return -100;
        }
    } else {
        if (!pVM->StackPopObject(&oidTarget) || !pVM->StackPopFloat(&fZoom) || !pVM->StackPopInteger(&nParam3) || !pVM->StackPopInteger(&nParam4)) {
            return -100;
        }
    }

    if (g_pAppManager->GetModule()->m_nActiveAreas > 0 && oidTarget != g_oidInvalid) {
        g_pAppManager->GetModule()->GetCameraController()->ApplyZoom(CObjectId(oidTarget), fZoom, nParam3, nParam4);
    }

    return 0;
}
