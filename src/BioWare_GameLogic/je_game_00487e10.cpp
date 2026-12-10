// Function: je_game_00487e10
// Address:  0x00487e10 (110 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:39:32.850Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00487e10
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetObjectType implements a NWScript virtual machine command handler that pops an object identifier, queries the object's type field (defaulting to -1 if invalid), and pushes the integer result onto the script stack.
 * 
 * Parameters: int nCommandId and int nNumParams (standard 8-byte __thiscall script command signature returning with ret 8).
 * 
 * Key globals and fields: g_pAppManager->m_pVirtualMachine (+0x9C) provides StackPopObject and StackPushInteger, g_pAppManager->GetClientExoApp() (+0xA0) provides GetGameObject(CObjectId*), and CGameObject stores m_nObjectType at +0x38.
 * 
 * Algorithm: Initializes nResult = -1 (or esi, -1) and calls StackPopObject(&oidTarget); returns -100 on underflow. Resolves pObj via GetGameObject(&oidLookup); if non-null, sets nResult = pObj->m_nObjectType. Pushes nResult via StackPushInteger and returns 0 on success or -99 on overflow.
 * 
 * Compiler codegen details: MSVC 7.1 allocates an 8-byte stack frame for the two CObjectId slots and lowers the final push check into branchless neg/sbb/and 0x63/add -99.
 */

struct CObjectId {
    unsigned int m_nId;
};

class CVirtualMachine {
public:
    int StackPushInteger(int nValue);
    int StackPopObject(CObjectId* pOutObj);
};

struct CGameObject {
    int m_nPad0[14];
    int m_nObjectType;
};

class CClientExoApp {
public:
    CGameObject* GetGameObject(CObjectId* pObjId);
};

class CAppManager {
public:
    int m_nPad0[39];
    CVirtualMachine* m_pVirtualMachine;
    CClientExoApp* m_pClientExoApp;

    CClientExoApp* GetClientExoApp() { return m_pClientExoApp; }
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetObjectType(int nCommandId, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandGetObjectType(int nCommandId, int nNumParams) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nResult = -1;
    CObjectId oidTarget;
    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }
    CObjectId oidLookup = oidTarget;
    CGameObject* pObj = g_pAppManager->GetClientExoApp()->GetGameObject(&oidLookup);
    if (pObj) {
        nResult = pObj->m_nObjectType;
    }
    if (!pVM->StackPushInteger(nResult)) {
        return -99;
    }
    return 0;
}
