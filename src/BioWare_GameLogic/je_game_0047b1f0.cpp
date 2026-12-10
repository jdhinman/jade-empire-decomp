// Function: je_game_0047b1f0
// Address:  0x0047b1f0 (253 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:36:52.400Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047b1f0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandActionDoCommand (0x0047B1F0) implements the NWScript ActionDoCommand() scripting command handler in the Aurora virtual machine command dispatcher.
 * 
 * Parameters (thiscall):
 * - this (ECX): CNWVirtualMachineCommands* command dispatcher instance.
 * - nCommandId ([esp+4]): int32_t VM command ID (unused directly inside the handler).
 * - nParameters ([esp+8]): int32_t parameter count passed by the script VM.
 * 
 * Key Structure Offsets:
 * - CNWVirtualMachineCommands + 0x08: CObjectId m_oidObjectRunScript (the object currently executing the script).
 * - CAppManager + 0x9C: CVirtualMachine* m_pVirtualMachine.
 * - CAppManager + 0xA0: CServerExoApp* m_pServerExoApp.
 * - CGameObject vtable + 0x7C: CServerObject* AsServerObject() virtual downcast.
 * - CServerObject + 0xA8: int32_t m_bCanQueueActions flag gating whether new script actions may be queued onto the object.
 * 
 * Algorithm & Side Effects:
 * 1. Retrieves the active CVirtualMachine pointer and resolves m_oidObjectRunScript via CServerExoApp::GetGameObject.
 * 2. If the running object no longer exists, deletes the null command pointer and returns 0.
 * 3. Pops the action closure command from the VM stack via CVirtualMachine::StackPopCommand(&pAction); returns VM error -100 (0xFFFFFF9C) on stack underflow/failure.
 * 4. Evaluates whether the object downcasts to CServerObject and has m_bCanQueueActions set. If not, destroys the popped command via CVirtualMachine::DestroyCommand(pAction) and returns 0.
 * 5. Otherwise enqueues action type 0x14 (group 0xFFFF, parameter type 5 = command closure, pCmd, and 22 zeroed trailing arguments) onto the CServerObject action queue via CServerObject::AddAction and returns 0.
 * 
 * Compiler Codegen Notes:
 * Evaluating the `AsServerObject() && AsServerObject()->m_bCanQueueActions` check into a local boolean before `if (!bCanQueue)` keeps the `DestroyCommand` failure path inline before the `AddAction` block, and copying `pAction` into a local pointer before the final `AsServerObject()` guard prompts MSVC 7.1 to load `pAction` into `edi` immediately after `pVM`'s live range ends.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;
};

class CVirtualMachine {
public:
    int32_t StackPopCommand(void** ppCommand);
    void DestroyCommand(void* pCommand);
};

class CServerObject {
public:
    uint8_t m_pad00[0xA8];
    int32_t m_bCanQueueActions;

    void AddAction(int32_t nActionId, int32_t nGroupId, int32_t nParamType, void* pParam,
                   int32_t p01, int32_t p02, int32_t p03, int32_t p04, int32_t p05,
                   int32_t p06, int32_t p07, int32_t p08, int32_t p09, int32_t p10,
                   int32_t p11, int32_t p12, int32_t p13, int32_t p14, int32_t p15,
                   int32_t p16, int32_t p17, int32_t p18, int32_t p19, int32_t p20,
                   int32_t p21, int32_t p22);
};

class CGameObject {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30();
    virtual CServerObject* AsServerObject();
};

class CServerExoApp {
public:
    CGameObject* GetGameObject(const CObjectId& oid);
};

class CAppManager {
public:
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    uint8_t m_pad00[0x08];
    CObjectId m_oidObjectRunScript;

    int32_t ExecuteCommandActionDoCommand(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandActionDoCommand(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pAppManager->GetVirtualMachine();
    CObjectId oidTarget = m_oidObjectRunScript;
    void* pAction = 0;

    CGameObject* pObj = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (pObj) {
        if (!pVM->StackPopCommand(&pAction)) {
            return -100;
        }

        bool bCanQueue = (pObj->AsServerObject() && pObj->AsServerObject()->m_bCanQueueActions);
        if (!bCanQueue) {
            pVM->DestroyCommand(pAction);
            return 0;
        }

        void* pCmd = pAction;
        if (pObj->AsServerObject()) {
            pObj->AsServerObject()->AddAction(0x14, 0xFFFF, 5, pCmd,
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        }
    } else {
        delete pAction;
    }

    return 0;
}
