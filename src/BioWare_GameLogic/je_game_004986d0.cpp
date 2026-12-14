// Function: je_game_004986d0
// Address:  0x004986d0 (125 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:47:21.139Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004986d0
/*
 * Notes:
 * NWScript virtual machine command handler in CNWVirtualMachineCommands that pops an object ID and a float parameter from the VM stack and forwards them to the active game module when at least one module is loaded.
 * 
 * Parameters & Struct Layout:
 * - this (CNWVirtualMachineCommands* in ECX), nCommandId (int, unused), nParameters (int, unused), callee-clean ret 0x8.
 * - g_pAppManager (global CAppManager*): CVirtualMachine* m_pVirtualMachine (+0x9c), CGameObjectArray* m_pObjectArray (+0xa0).
 * - CGameObjectArray: uint32_t m_nModuleCount at +0x1ec.
 * - CObjectID: 4-byte object identifier struct with an explicit copy constructor.
 * 
 * Algorithm & Side Effects:
 * - Calls StackPopObject(&oidTarget) and StackPopFloat(&fValue); if either fails, returns -100 (0xffffff9c).
 * - If g_pAppManager->GetObjectArray()->m_nModuleCount > 0, fetches the active CGameModule* via GetModule() and invokes SetObjectFloatParam(oidTarget, fValue).
 * - Returns 0 on completion.
 * 
 * Compiler Codegen:
 * - The explicit CObjectID copy constructor emits push ecx / mov eax, esp / mov [eax], edx for the by-value CObjectID argument, while the inline GetObjectArray() accessor aligns MSVC 7.1's exact eax/ecx/edx scratch register phase.
 */

#include "je_common.h"

struct CObjectID {
    uint32_t m_nId;
    CObjectID() {}
    CObjectID(const CObjectID& rOther) : m_nId(rOther.m_nId) {}
};

class CVirtualMachine {
public:
    int StackPopObject(CObjectID* pObjectId);
    int StackPopFloat(float* pValue);
};

class CGameModule {
public:
    void SetObjectFloatParam(CObjectID oidTarget, float fValue);
};

class CGameObjectArray {
public:
    unsigned char m_pad00[0x1ec];
    uint32_t m_nModuleCount;

    CGameModule* GetModule();
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;

    CGameObjectArray* GetObjectArray() { return m_pObjectArray; }
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandSetModuleObjectFloat(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandSetModuleObjectFloat(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CObjectID oidTarget;
    float fValue;
    if (!pVM->StackPopObject(&oidTarget) || !pVM->StackPopFloat(&fValue)) {
        return -100;
    }

    if (g_pAppManager->GetObjectArray()->m_nModuleCount > 0) {
        g_pAppManager->GetObjectArray()->GetModule()->SetObjectFloatParam(oidTarget, fValue);
    }

    return 0;
}
