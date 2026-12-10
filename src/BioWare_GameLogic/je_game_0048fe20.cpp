// Function: je_game_0048fe20
// Address:  0x0048fe20 (246 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:53:49.809Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048fe20
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetContainerSlotValue (VA 0x0048fe20, BioWare_GameLogic.cpp) implements a pair of NWScript engine commands (distinguished by nCommandId == 0x17D) that query a keyed slot value from a game object's container/property table and push the integer result onto the VM stack.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CNWVirtualMachineCommands instance (unused).
 * - nCommandId ([esp+4]): NWScript command ID selecting GetSlotPrimaryValue (0x17D, 0x004fa2a0) vs GetSlotSecondaryValue (else, 0x004fa3c0); ret 0x8.
 * - nParameters ([esp+8]): parameter count (unused).
 * - g_pAppManager (0x0076c924): +0x9C CVirtualMachine*, +0xA0 CServerExoApp*.
 * - CGameObject vtable +0x40: AsContainer() -> CSWSContainerObject* (vtable +0x78 GetPropertyTable()).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes nResult = 0 and pops oidTarget via StackPopObject (0x00694ca0) and nKey via StackPopInteger (0x006948f0), returning -100 (0xFFFFFF9C) on stack underflow.
 * 2. Resolves pObj via CServerExoApp::GetGameObject (0x00461950); if pObj and pObj->AsContainer() are non-null, looks up nKey via CPropertyTable::FindEntryIndex (0x004e1d70).
 * 3. If found, dispatches GetSlotPrimaryValue or GetSlotSecondaryValue depending on nCommandId == 0x17D; otherwise sets nResult = -1.
 * 4. Pushes nResult via StackPushInteger (0x00694940), returning 0 on success or -99 (0xFFFFFF9D) on stack overflow.
 * 
 * Compiler Codegen Notes:
 * Using inline getters CAppManager::GetServerExoApp() and CAppManager::GetVirtualMachine() reproduces the exact ECX/EDX/EAX scratch register schedule on both calls, while MSVC 7.1 hoists the shared AsContainer() call and argument pushes before the nCommandId == 0x17D branch.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;
    CObjectId(uint32_t nId) : m_nId(nId) {}
};

class CPropertyTable {
public:
    int32_t FindEntryIndex(int32_t nKey, int32_t* pOutIndex);
};

class CSWSContainerObject {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29();
    virtual CPropertyTable* GetPropertyTable();

    void GetSlotPrimaryValue(int32_t nIndex, int32_t* pOutValue);
    void GetSlotSecondaryValue(int32_t nIndex, int32_t* pOutValue);
};

class CGameObject {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual CSWSContainerObject* AsContainer();
};

class CVirtualMachine {
public:
    int32_t StackPopObject(uint32_t* pOid);
    int32_t StackPopInteger(int32_t* pValue);
    int32_t StackPushInteger(int32_t nValue);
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
    int32_t ExecuteCommandGetContainerSlotValue(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandGetContainerSlotValue(int32_t nCommandId, int32_t nParameters) {
    int32_t nResult = 0;
    int32_t nSlotIndex;
    uint32_t oidTarget;
    int32_t nKey;

    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopObject(&oidTarget) || !pVM->StackPopInteger(&nKey)) {
        return -100;
    }

    CGameObject* pObj = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (pObj && pObj->AsContainer()) {
        if (pObj->AsContainer()->GetPropertyTable()->FindEntryIndex(nKey, &nSlotIndex)) {
            if (nCommandId == 0x17D) {
                pObj->AsContainer()->GetSlotPrimaryValue(nSlotIndex, &nResult);
            } else {
                pObj->AsContainer()->GetSlotSecondaryValue(nSlotIndex, &nResult);
            }
        } else {
            nResult = -1;
        }
    }

    if (!g_pAppManager->GetVirtualMachine()->StackPushInteger(nResult)) {
        return -99;
    }
    return 0;
}
