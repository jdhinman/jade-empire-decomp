// Function: je_game_0048a360
// Address:  0x0048a360 (124 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:27:05.851Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048a360
/*
 * Notes:
 * NWScript virtual machine command handler in CNWVirtualMachineCommands that pops an object ID, resolves it through the global CGameObjectArray, checks its area-object cast interface, and pushes OBJECT_INVALID (0xffffffff) onto the VM stack.
 * 
 * Parameters & Struct Layout:
 * - this (CNWVirtualMachineCommands* in ECX), nCommandId (int, unused), nParameters (int, unused), callee-clean ret 0x8.
 * - g_pAppManager: m_pVirtualMachine (CVirtualMachine*) at +0x9c, m_pObjectArray (CGameObjectArray*) at +0xa0.
 * - CGameObject vtable slot +0x24: virtual CGameAreaObject* AsAreaObject().
 * 
 * Algorithm & Side Effects:
 * - Calls CVirtualMachine::StackPopObject(&oidObject); returns -100 (0xffffff9c) if the VM stack pop fails.
 * - Copies the popped object ID to a local slot and calls CGameObjectArray::GetGameObject(&oidCopy).
 * - If the resolved CGameObject* is non-null and pObj->AsAreaObject() is non-null, calls pObj->AsAreaObject() a second time for an inlined stub getter returning OBJECT_INVALID (0xffffffff).
 * - Calls CVirtualMachine::StackPushObject(0xffffffff) and returns 0 on success or -99 (0xffffff9d) on push failure.
 * 
 * Compiler Codegen:
 * - Holding g_pAppManager->m_pObjectArray in a local pointer matches MSVC 7.1's exact scratch register allocation (eax for g_pAppManager, edx for oidCopy, eax/edx for the two vtable+0x24 calls) and branchless neg/sbb/and 0x63/add -99 return.
 */

#include "je_common.h"

class CGameAreaObject {
public:
    uint32_t GetStubObjectId() { return 0xffffffff; }
};

class CGameObject {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual CGameAreaObject* AsAreaObject() = 0;
};

class CVirtualMachine {
public:
    int StackPopObject(uint32_t* pObjectId);
    int StackPushObject(uint32_t oidValue);
};

class CGameObjectArray {
public:
    CGameObject* GetGameObject(uint32_t* pObjectId);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetAreaObjectStub(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetAreaObjectStub(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    uint32_t oidObject;
    if (!pVM->StackPopObject(&oidObject)) {
        return -100;
    }

    uint32_t oidCopy = oidObject;
    CGameObjectArray* pArray = g_pAppManager->m_pObjectArray;
    CGameObject* pObj = pArray->GetGameObject(&oidCopy);
    uint32_t oidResult = 0xffffffff;
    if (pObj != NULL && pObj->AsAreaObject() != NULL) {
        oidResult = pObj->AsAreaObject()->GetStubObjectId();
    }

    return pVM->StackPushObject(oidResult) ? 0 : -99;
}
