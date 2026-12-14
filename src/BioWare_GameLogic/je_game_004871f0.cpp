// Function: je_game_004871f0
// Address:  0x004871f0 (156 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:40:34.634Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004871f0
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandGetCreatureStatsField (0x004871f0, 156 bytes) implements an NWScript virtual machine query command that pops a target object ID from the VM stack, resolves it to a CNWSCreature, reads an integer attribute from CNWSCreatureStats at offset +0x338, and pushes the result onto the VM stack.
 * 
 * Parameters & Key Fields:
 * - this (CVirtualMachineCommands*): Script command dispatcher (unused).
 * - nCommandId (int), nParameters (int): Standard VM command handler arguments (cleaned via ret 8).
 * - g_pAppManager (0x0076c924): Global application manager holding CVirtualMachine* (+0x9c) and CServerExoApp* (+0xa0).
 * - CNWSCreature::m_pStats (+0x358): Pointer to CNWSCreatureStats containing m_nAttributeValue (+0x338, int).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes nResult = 0 and pops oid via StackPopObject(&oid) (0x00694ca0); returns VM error -100 (0xffffff9c) on stack underflow.
 * 2. Resolves oid via GetServerExoApp()->GetGameObject(&oidLookup) (0x00461950).
 * 3. If pObj != NULL, pObj->AsNWSCreature() (vtable +0x18) != NULL, and m_pStats != NULL, reads m_pStats->m_nAttributeValue into nResult.
 * 4. Pushes nResult via StackPushInteger (0x00694940), returning 0 on success or VM error -99 (0xffffff9d) branchlessly.
 * 
 * Compiler & Codegen Notes:
 * - Shrink-wraps push esi / pop esi past StackPopObject and reserves 8 bytes for oid and oidLookup.
 */

#include "je_common.h"

struct CNWSCreatureStats {
    unsigned char m_pad00[0x338];
    int m_nAttributeValue;
};

struct CNWSCreature {
    unsigned char m_pad00[0x358];
    CNWSCreatureStats* m_pStats;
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
    int ExecuteCommandGetCreatureStatsField(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::ExecuteCommandGetCreatureStatsField(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nResult = 0;
    unsigned long oid;

    if (!pVM->StackPopObject(&oid)) {
        return -100;
    }

    unsigned long oidLookup = oid;
    CGameObject* pObj = g_pAppManager->GetServerExoApp()->GetGameObject(&oidLookup);
    if (pObj != 0 && pObj->AsNWSCreature() != 0 && pObj->AsNWSCreature()->m_pStats != 0) {
        nResult = pObj->AsNWSCreature()->m_pStats->m_nAttributeValue;
    }

    if (!pVM->StackPushInteger(nResult)) {
        return -99;
    }
    return 0;
}
