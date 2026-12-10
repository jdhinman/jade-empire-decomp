// Function: je_game_00482420
// Address:  0x00482420 (375 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:46:30.715Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00482420
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandGetCreatureStat implements six NWScript virtual machine commands (command IDs 793 through 798 / 0x319..0x31E) that query floating-point stat values from a target creature object in the Jade Empire scripting engine.
 * 
 * Parameters: int nCommandId (dispatched via a 6-entry jump table at 0x4824F4 mapping IDs 793..798 to stat indices 0..5) and int nNumParams (unused).
 * 
 * Algorithm: obtains CVirtualMachine* pVM from g_pAppManager->m_pVirtualMachine (offset +0x9C) and pops an object ID via pVM->StackPopObject(&nObjId), returning VM error code -100 (0xFFFFFF9C) on stack underflow. Initializes fResult to 0.0f, copies nObjId into nLookupId, and looks up the object via g_pAppManager->m_pClientExoApp->GetGameObject(&nLookupId) (m_pClientExoApp at offset +0xA0). If the object exists and pObj->AsCreature() (vtable offset +0x18) returns a non-null CCreature*, it dispatches on nCommandId (793..798) to invoke pObj->AsCreature()->GetStatValue(0..5) and stores the returned float into fResult. Finally, it pushes fResult onto the VM stack via pVM->StackPushFloat(fResult), returning 0 on success or -99 (0xFFFFFF9D) on failure.
 * 
 * Under MSVC 7.1 /O2, caching g_pAppManager->m_pClientExoApp into a local pClient after nLookupId snaps the scratch-register phase at instruction 16, cascading through all six switch cases and the final StackPushFloat push to match all 74 instructions with zero stack delta.
 */

class CCreature {
public:
    float GetStatValue(int nStatType);
};

class CGameObject {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14();
    virtual CCreature* AsCreature();
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* pObjId);
    int StackPushFloat(float fValue);
};

class CClientExoApp {
public:
    CGameObject* GetGameObject(unsigned int* pObjId);
};

class CAppManager {
public:
    int m_nPad0[39];
    CVirtualMachine* m_pVirtualMachine;
    CClientExoApp* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCommands {
public:
    int ExecuteCommandGetCreatureStat(int nCommandId, int nNumParams);
};

int CVirtualMachineCommands::ExecuteCommandGetCreatureStat(int nCommandId, int nNumParams) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    unsigned int nObjId;
    float fResult = 0.0f;
    if (!pVM->StackPopObject(&nObjId)) {
        return -100;
    }
    unsigned int nLookupId = nObjId;
    CClientExoApp* pClient = g_pAppManager->m_pClientExoApp;
    CGameObject* pObj = pClient->GetGameObject(&nLookupId);
    if (pObj != 0 && pObj->AsCreature() != 0) {
        switch (nCommandId) {
        case 793:
            fResult = pObj->AsCreature()->GetStatValue(0);
            break;
        case 794:
            fResult = pObj->AsCreature()->GetStatValue(1);
            break;
        case 795:
            fResult = pObj->AsCreature()->GetStatValue(2);
            break;
        case 796:
            fResult = pObj->AsCreature()->GetStatValue(3);
            break;
        case 797:
            fResult = pObj->AsCreature()->GetStatValue(4);
            break;
        case 798:
            fResult = pObj->AsCreature()->GetStatValue(5);
            break;
        }
    }
    if (!pVM->StackPushFloat(fResult)) {
        return -99;
    }
    return 0;
}
