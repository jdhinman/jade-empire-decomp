// Function: je_game_00484ba0
// Address:  0x00484ba0 (146 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:20:05.436Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00484ba0
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandGetIsCreatureValid (0x00484ba0, 146 bytes) implements an NWScript virtual machine query command that pops a target object ID from the VM stack, verifies it resolves to a creature object, checks whether CAppManager's tracked object ID at +0xeb88 is valid (not equal to OBJECT_INVALID), and pushes the resulting boolean integer onto the VM stack.
 * 
 * Parameters & Key Fields:
 * - this (CVirtualMachineCommands*): Script command dispatcher (unused in body).
 * - nCommandId (int), nParameters (int): Standard VM command handler arguments (cleaned via ret 8).
 * - g_pAppManager (0x0076c924): Global application manager holding CVirtualMachine* (+0x9c), CServerExoApp* (+0xa0), and m_oidSpecialObject (+0xeb88).
 * - g_oidInvalid (0x006e832c): Sentinel OBJECT_INVALID value (0xffffffff).
 * 
 * Algorithm & Side Effects:
 * 1. Pops an object ID via pVM->StackPopObject(&oid) (0x00694ca0); returns VM error -100 (0xffffff9c) on stack underflow.
 * 2. Resolves the object via g_pAppManager->m_pServerExoApp->GetGameObject(&oidLookup) (0x00461950).
 * 3. If the object exists and AsNWSCreature() (vtable +0x18) returns non-null, sets bResult = (g_pAppManager->m_oidSpecialObject != g_oidInvalid); otherwise sets bResult = 0.
 * 4. Pushes bResult via pVM->StackPushInteger(bResult) (0x00694940), returning 0 on success or VM error -99 (0xffffff9d) on failure.
 * 
 * Compiler & Codegen Notes:
 * - StackPushInteger's boolean return is converted branchlessly to 0 / -99 via neg/sbb/and 0x63/add -99.
 */

#include "je_common.h"

class CNWSCreature;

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
    int StackPopObject(unsigned long* pObjectId);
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
    unsigned char m_padA4[0xEAE4];
    unsigned long m_oidSpecialObject;
};

extern CAppManager* g_pAppManager;
extern unsigned long g_oidInvalid;

class CVirtualMachineCommands {
public:
    int ExecuteCommandGetIsCreatureValid(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::ExecuteCommandGetIsCreatureValid(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int bResult = 0;
    unsigned long oid;
    if (!pVM->StackPopObject(&oid)) {
        return -100;
    }

    unsigned long oidLookup = oid;
    CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
    CGameObject* pObj = pServer->GetGameObject(&oidLookup);
    if (pObj != 0) {
        if (pObj->AsNWSCreature() != 0) {
            bResult = (g_pAppManager->m_oidSpecialObject != g_oidInvalid);
        } else {
            bResult = 0;
        }
    }

    if (!pVM->StackPushInteger(bResult)) {
        return -99;
    }
    return 0;
}
