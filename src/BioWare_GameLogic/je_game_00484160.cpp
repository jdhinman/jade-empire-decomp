// Function: je_game_00484160
// Address:  0x00484160 (160 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:54:09.805Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00484160
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetObjectCondition implements an NWScript virtual machine command handler that pops a target object ID, queries the resolved object via dynamic type downcasts to `CCreatureObject` or `CPlaceableObject`, and pushes the resulting integer state onto the VM stack.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CNWVirtualMachineCommands*` (unused in this handler).
 * - `nCommandID` and `nNumParams`: standard NWScript command dispatch parameters (`ret 0x8`).
 * - `g_pGameApp`: global application singleton holding `CVirtualMachine* m_pVirtualMachine` (`+0x9C`) and `CObjectManager* m_pObjectManager` (`+0xA0`, accessed through inline `GetObjectManager()`).
 * - `CGameObject`: polymorphic base with virtual downcasts `AsCreature()` at vtable `+0x28` (slot 10) and `AsPlaceable()` at vtable `+0x3C` (slot 15).
 * - `CPlaceableObject`: stores `int m_nConditionValue` at offset `+0x430`.
 * 
 * Algorithm and Side Effects:
 * 1. Caches `pVM = g_pGameApp->m_pVirtualMachine` and pops `nObjectID` via `StackPopObject(&nObjectID)`, returning `-100` (`0xFFFFFF9C`) on underflow.
 * 2. Initializes `nResult = 0` and resolves `pObject = g_pGameApp->GetObjectManager()->GetObjectByID(nObjectID)`.
 * 3. If `pObject != 0`: when `pObject->AsCreature()` is non-null, calls `AsCreature()->GetConditionValue()`; otherwise when `pObject->AsPlaceable()` is non-null, reads `AsPlaceable()->m_nConditionValue`.
 * 4. Pushes `nResult` via `pVM->StackPushInteger(nResult)`, returning `0` on success or `-99` (`0xFFFFFF9D`) on stack overflow.
 * 
 * Compiler Notes:
 * MSVC 7.1 `/O2` lazily pushes `esi` and `edi` after the `StackPopObject` error guard, uses inline `GetObjectManager()` to place `g_pGameApp` in `eax` and `&tmp` in `edx`, and emits branchless `neg/sbb/and/add` for the push return status.
 */

#include "je_common.h"

struct CVirtualMachine {
    int StackPopObject(uint32_t* pObjectID);
    int StackPushInteger(int nValue);
};

struct CCreatureObject {
    int GetConditionValue();
};

struct CPlaceableObject {
    uint8_t m_pad00[0x430];
    int m_nConditionValue;
};

struct CGameObject {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09();
    virtual CCreatureObject* AsCreature(); // +0x28 (slot 10)
    virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual CPlaceableObject* AsPlaceable(); // +0x3C (slot 15)
};

struct CObjectManager {
    CGameObject* GetObjectByID(const int& nObjectID);
};

struct CGameApp {
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CObjectManager* m_pObjectManager;

    CObjectManager* GetObjectManager() { return m_pObjectManager; }
};

extern CGameApp* g_pGameApp;

struct CNWVirtualMachineCommands {
    int ExecuteCommandGetObjectCondition(int nCommandID, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandGetObjectCondition(int nCommandID, int nNumParams) {
    CVirtualMachine* pVM = g_pGameApp->m_pVirtualMachine;
    uint32_t nObjectID;

    if (!pVM->StackPopObject(&nObjectID)) {
        return -100;
    }

    int nResult = 0;
    CGameObject* pObject = g_pGameApp->GetObjectManager()->GetObjectByID(nObjectID);
    if (pObject != 0) {
        if (pObject->AsCreature() != 0) {
            nResult = pObject->AsCreature()->GetConditionValue();
        } else if (pObject->AsPlaceable() != 0) {
            nResult = pObject->AsPlaceable()->m_nConditionValue;
        }
    }

    return pVM->StackPushInteger(nResult) ? 0 : -99;
}
