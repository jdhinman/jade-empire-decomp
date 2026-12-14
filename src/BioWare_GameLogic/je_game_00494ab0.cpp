// Function: je_game_00494ab0
// Address:  0x00494ab0 (122 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:27:39.600Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00494ab0
/*
 * Notes:
 * NWScript virtual machine command handler in CNWVirtualMachineCommands that pops an object ID and a float parameter, resolves the game object via CGameObjectArray, checks its creature interface, and invokes a stubbed-out setter before returning success.
 * 
 * Parameters & Struct Layout:
 * - this (CNWVirtualMachineCommands* in ECX), nCommandId (int, unused), nParameters (int, unused), callee-clean ret 0x8.
 * - g_pAppManager: m_pVirtualMachine (CVirtualMachine*) at +0x9c, m_pObjectArray (CGameObjectArray*) at +0xa0.
 * - CGameObject vtable slot +0x3c: virtual CGameCreature* AsCreature().
 * 
 * Algorithm & Side Effects:
 * - Pops oidObject via CVirtualMachine::StackPopObject(&oidObject) and fValue via CVirtualMachine::StackPopFloat(&fValue); if either pop fails, returns -100 (0xffffff9c).
 * - Copies oidObject into a local slot and calls CGameObjectArray::GetGameObject(&oidCopy).
 * - If pObj is non-null and pObj->AsCreature() returns non-null, calls pObj->AsCreature() a second time for an inlined no-op setter (preserving the virtual call side effect), then returns 0.
 * 
 * Compiler Codegen:
 * - Because the VM pointer is no longer needed after the two stack pops, MSVC 7.1 reuses ESI for the returned CGameObject* and loads g_pAppManager directly into ECX before indexing m_pObjectArray at +0xa0.
 */

#include "je_common.h"

class CGameCreature {
public:
    void SetStubFloat(float) {}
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
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual CGameCreature* AsCreature() = 0;
};

class CVirtualMachine {
public:
    int StackPopObject(uint32_t* pObjectId);
    int StackPopFloat(float* pValue);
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
    int ExecuteCommandSetCreatureStub(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandSetCreatureStub(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    uint32_t oidObject;
    float fValue;
    if (!pVM->StackPopObject(&oidObject)) {
        return -100;
    }
    if (!pVM->StackPopFloat(&fValue)) {
        return -100;
    }

    uint32_t oidCopy = oidObject;
    CGameObjectArray* pArray = g_pAppManager->m_pObjectArray;
    CGameObject* pObj = pArray->GetGameObject(&oidCopy);
    if (pObj != NULL && pObj->AsCreature() != NULL) {
        pObj->AsCreature()->SetStubFloat(fValue);
    }

    return 0;
}
