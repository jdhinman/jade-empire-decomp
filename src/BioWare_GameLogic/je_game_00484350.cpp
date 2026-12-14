// Function: je_game_00484350
// Address:  0x00484350 (147 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:20:53.916Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00484350
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandGetObjectProperty (0x00484350, 147 bytes) implements an NWScript virtual machine query command that pops a property index and target object ID from the VM stack, retrieves the object's property component via virtual slot +0x80, reads its integer value, and pushes the result onto the VM stack.
 * 
 * Parameters & Key Fields:
 * - this (CVirtualMachineCommands*): Script command dispatcher (unused).
 * - nCommandId (int), nParameters (int): Standard VM command handler arguments (cleaned via ret 8).
 * - g_pAppManager (0x0076c924): Global application manager holding CVirtualMachine* (+0x9c) and CServerExoApp* (+0xa0).
 * 
 * Algorithm & Side Effects:
 * 1. Pops nPropertyId via pVM->StackPopInteger(&nPropertyId) (0x006948f0) and oid via pVM->StackPopObject(&oid) (0x00694ca0); either failure returns VM error -100 (0xffffff9c).
 * 2. Resolves oid via g_pAppManager->m_pServerExoApp->GetGameObject(&oidLookup) (0x00461950).
 * 3. If the object exists, calls pObj->GetProperty(nPropertyId) (vtable +0x80) and reads its integer value via CObjectProperty::GetValue() (0x004e0130); otherwise leaves nResult as 0.
 * 4. Pushes nResult via pVM->StackPushInteger(nResult) (0x00694940), returning 0 on success or VM error -99 (0xffffff9d) on failure.
 * 
 * Compiler & Codegen Notes:
 * - Stack frame reserves 0xc bytes for nPropertyId ([esp+0x10]), oidLookup ([esp+0xc]), and oid ([esp+0x8]); the final return uses the branchless neg/sbb/and 0x63/add -99 idiom.
 */

#include "je_common.h"

class CObjectProperty {
public:
    int GetValue();
};

class CGameObject {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual CObjectProperty* GetProperty(int nPropertyId);
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pOut);
    int StackPopObject(unsigned long* pOut);
    int StackPushInteger(int nValue);
};

class CServerExoApp {
public:
    CGameObject* GetGameObject(unsigned long* pObjectId);
};

struct CAppManager {
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCommands {
public:
    int ExecuteCommandGetObjectProperty(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::ExecuteCommandGetObjectProperty(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nResult = 0;
    int nPropertyId;
    if (!pVM->StackPopInteger(&nPropertyId)) {
        return -100;
    }

    unsigned long oid;
    if (!pVM->StackPopObject(&oid)) {
        return -100;
    }

    unsigned long oidLookup = oid;
    CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
    CGameObject* pObj = pServer->GetGameObject(&oidLookup);
    if (pObj != 0) {
        nResult = pObj->GetProperty(nPropertyId)->GetValue();
    }

    if (!pVM->StackPushInteger(nResult)) {
        return -99;
    }
    return 0;
}
