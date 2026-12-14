// Function: je_game_00484ce0
// Address:  0x00484ce0 (156 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:40:05.360Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00484ce0
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandGetCreatureFloatStat (0x00484ce0, 156 bytes) implements an NWScript virtual machine query command that pops a target object ID from the VM stack, resolves it to a CNWSCreature, reads a floating-point creature attribute via 0x004be950, and pushes the resulting float onto the VM stack.
 * 
 * Parameters & Key Fields:
 * - this (CVirtualMachineCommands*): Script command dispatcher (unused).
 * - nCommandId (int), nParameters (int): Standard VM command handler arguments (cleaned via ret 8).
 * - g_pAppManager (0x0076c924): Global application manager holding CVirtualMachine* (+0x9c) and CServerExoApp* (+0xa0).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes fResult = 0.0f and pops oid via StackPopObject(&oid) (0x00694ca0); returns VM error -100 (0xffffff9c) on stack underflow.
 * 2. Resolves oid via GetServerExoApp()->GetGameObject(&oidLookup) (0x00461950).
 * 3. If the object exists and AsNWSCreature() (vtable +0x18) is non-null, invokes GetCreatureStatFloat() (0x004be950) via a second AsNWSCreature() call and stores the x87 float result into fResult; otherwise sets fResult = 0.0f.
 * 4. Pushes fResult via StackPushFloat (0x006949c0), returning 0 on success or VM error -99 (0xffffff9d) branchlessly.
 * 
 * Compiler & Codegen Notes:
 * - Shrink-wraps push esi / pop esi past the initial StackPopObject check and reserves 0xc bytes for fResult, oid, and oidLookup.
 */

#include "je_common.h"

class CNWSCreature {
public:
    float GetCreatureStatFloat();
};

class CGameObject {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual CNWSCreature* AsNWSCreature();
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned long* pOut);
    int StackPushFloat(float fValue);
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
    int ExecuteCommandGetCreatureFloatStat(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::ExecuteCommandGetCreatureFloatStat(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    unsigned long oid;
    float fResult = 0.0f;

    if (!pVM->StackPopObject(&oid)) {
        return -100;
    }

    unsigned long oidLookup = oid;
    CGameObject* pObj = g_pAppManager->GetServerExoApp()->GetGameObject(&oidLookup);
    if (pObj != 0) {
        if (pObj->AsNWSCreature() != 0) {
            fResult = pObj->AsNWSCreature()->GetCreatureStatFloat();
        } else {
            fResult = 0.0f;
        }
    }

    if (!pVM->StackPushFloat(fResult)) {
        return -99;
    }
    return 0;
}
