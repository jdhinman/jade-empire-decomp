// Function: je_game_00492a80
// Address:  0x00492a80 (164 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:47:32.689Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00492a80
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandSetAreaValue (0x00492a80, 164 bytes) implements an NWScript virtual machine command that pops a target object ID and an integer value from the VM stack, writes the integer into offset +0x500 of the subtype returned by virtual slot +0x3c, and pushes a boolean success integer (1 or 0) onto the VM stack.
 * 
 * Parameters & Key Fields:
 * - this (CVirtualMachineCommands*): Script command dispatcher (unused).
 * - nCommandId (int), nParameters (int): Standard VM command handler arguments (cleaned via ret 8).
 * - g_pAppManager (0x0076c924): Global application manager holding CVirtualMachine* (+0x9c) and CServerExoApp* (+0xa0).
 * - CGameObject vtable +0x3c (AsSubObject): Returns a subtype pointer whose +0x500 field is updated with nValue.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes nResult = 0 and nValue = 0, then pops oid via StackPopObject (0x00694ca0) and nValue via StackPopInteger (0x006948f0); returns VM error -100 (0xffffff9c) if either fails.
 * 2. Resolves oid via GetServerExoApp()->GetGameObject(&oidLookup) (0x00461950).
 * 3. If pObj != NULL and pObj->AsSubObject() != NULL, writes nValue into m_nField500 (+0x500) and sets nResult = 1.
 * 4. Pushes nResult via StackPushInteger (0x00694940), returning 0 on success or VM error -99 (0xffffff9d) branchlessly.
 */

#include "je_common.h"

struct CNWSSubObject {
    unsigned char m_pad00[0x500];
    int m_nField500;
    void SetField500(int v) { m_nField500 = v; }
};

class CGameObject {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38();
    virtual CNWSSubObject* AsSubObject();
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned long* pOut);
    int StackPopInteger(int* pOut);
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
    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCommands {
public:
    int ExecuteCommandSetAreaValue(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::ExecuteCommandSetAreaValue(int nCommandId, int nParameters) {
    int nResult = 0;
    int nValue = 0;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    unsigned long oid;

    if (!pVM->StackPopObject(&oid) || !pVM->StackPopInteger(&nValue)) {
        return -100;
    }

    unsigned long oidLookup = oid;
    CGameObject* pObj = g_pAppManager->GetServerExoApp()->GetGameObject(&oidLookup);
    if (pObj != 0 && pObj->AsSubObject() != 0) {
        pObj->AsSubObject()->SetField500(nValue);
        nResult = 1;
    }

    if (!pVM->StackPushInteger(nResult)) {
        return -99;
    }
    return 0;
}
