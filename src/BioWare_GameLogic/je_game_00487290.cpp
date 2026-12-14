// Function: je_game_00487290
// Address:  0x00487290 (124 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:26:46.810Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00487290
/*
 * Notes:
 * NWScript virtual machine command handler in CNWVirtualMachineCommands that pops a target object ID, resolves the object via the global object array, checks its creature interface, and pushes a default zero result back onto the VM stack.
 * 
 * Parameters & Struct Layout:
 * - this (CNWVirtualMachineCommands* in ECX), nCommandId (int, unused), nParameters (int, unused), callee-clean ret 0x8.
 * - g_pAppManager (global pointer): m_pVirtualMachine (CVirtualMachine*) at +0x9c, m_pObjectArray (CGameObjectArray*) at +0xa0.
 * - CGameObject vtable slot +0x3c: virtual CGameCreature* AsCreature().
 * 
 * Algorithm & Side Effects:
 * - Calls CVirtualMachine::StackPopObject(&oidObject); on failure returns -100 (0xffffff9c, VM stack underflow error).
 * - Copies oidObject into a local lookup variable and calls CGameObjectArray::GetGameObject(&oidCopy).
 * - If the returned CGameObject* is non-null and pObj->AsCreature() returns non-null, invokes pObj->AsCreature() again for an inlined zero-returning getter, preserving the virtual call side effect while constant-folding the return value to 0.0f.
 * - Pushes 0.0f via CVirtualMachine::StackPushFloat(0.0f) and returns 0 on success or -99 (0xffffff9d) on push failure.
 * 
 * Compiler Codegen:
 * - Caching g_pAppManager->m_pObjectArray in a local pointer aligns MSVC 7.1's scratch register round-robin phase (eax for g_pAppManager, edx for oid copy, eax/edx for the two vtable+0x3c calls) and emits the branchless neg/sbb/and 0x63/add -99 epilogue.
 */

#include "je_common.h"

class CGameCreature {
public:
    float GetStubFloat() { return 0.0f; }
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
    int StackPushFloat(float fValue);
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
    int ExecuteCommandGetCreatureStub(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetCreatureStub(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    uint32_t oidObject;
    if (!pVM->StackPopObject(&oidObject)) {
        return -100;
    }

    uint32_t oidCopy = oidObject;
    CGameObjectArray* pArray = g_pAppManager->m_pObjectArray;
    CGameObject* pObj = pArray->GetGameObject(&oidCopy);
    float fResult = 0.0f;
    if (pObj != NULL && pObj->AsCreature() != NULL) {
        fResult = pObj->AsCreature()->GetStubFloat();
    }

    return pVM->StackPushFloat(fResult) ? 0 : -99;
}
