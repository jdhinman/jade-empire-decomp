// Function: je_game_00488770
// Address:  0x00488770 (160 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:56:54.005Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00488770
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetActorState implements an NWScript virtual machine command handler that pops a target object ID and an integer index, resolves the actor object via virtual downcast (vtable `+0x18`), queries its indexed state value, and pushes the result (or `-1` if invalid) onto the VM stack.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CNWVirtualMachineCommands*` (unused in this handler).
 * - `nCommandID` and `nNumParams`: standard NWScript command dispatch arguments (`ret 0x8`).
 * - `g_pGameApp`: global application singleton holding `CVirtualMachine* m_pVirtualMachine` (`+0x9C`) and `CObjectManager* m_pObjectManager` (`+0xA0`, accessed via inline `GetObjectManager()`).
 * - `CGameObject`: polymorphic base exposing virtual `AsActor()` at vtable `+0x18` (slot 6), returning `CActorObject*` (`QueryIndexedState(int)`).
 * - Local 12-byte stack frame (`sub esp, 0xc`): `uint32_t nObjectID` at `[esp+0x8]`, `const int&` conversion temp at `[esp+0xC]`, and `int nIndex` at `[esp+0x10]`.
 * 
 * Algorithm and Side Effects:
 * 1. Caches `pVM = g_pGameApp->m_pVirtualMachine` and initializes `nResult = -1`.
 * 2. Pops `nObjectID` via `StackPopObject(&nObjectID)` and `nIndex` via `StackPopInteger(&nIndex)`; if either fails, returns `-100` (`0xFFFFFF9C`).
 * 3. Resolves `pObject = g_pGameApp->GetObjectManager()->GetObjectByID(nObjectID)`. If `pObject != 0` and `pObject->AsActor() != 0`, sets `nResult = pObject->AsActor()->QueryIndexedState(nIndex)`.
 * 4. Pushes `nResult` via `pVM->StackPushInteger(nResult)`, returning `0` on success or `-99` (`0xFFFFFF9D`) on overflow.
 * 
 * Compiler Notes:
 * Using `if (!pop1) return -100; else if (!pop2) return -100; else { ... }` places the shared `return -100` epilogue immediately after `StackPopObject` so `StackPopInteger` branches backward to it, while `GetObjectManager()` aligns the `ecx`/`edx` scratch register phase.
 */

#include "je_common.h"

struct CVirtualMachine {
    int StackPopObject(uint32_t* pObjectID);
    int StackPopInteger(int* pValue);
    int StackPushInteger(int nValue);
};

struct CActorObject {
    int QueryIndexedState(int nIndex);
};

struct CGameObject {
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual CActorObject* AsActor(); // +0x18 (slot 6)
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
    int ExecuteCommandGetActorState(int nCommandID, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandGetActorState(int nCommandID, int nNumParams) {
    CVirtualMachine* pVM = g_pGameApp->m_pVirtualMachine;
    int nIndex;
    uint32_t nObjectID;
    int nResult = -1;

    if (!pVM->StackPopObject(&nObjectID)) {
        return -100;
    } else if (!pVM->StackPopInteger(&nIndex)) {
        return -100;
    } else {
        CGameObject* pObject = g_pGameApp->GetObjectManager()->GetObjectByID(nObjectID);
        if (pObject != 0 && pObject->AsActor() != 0) {
            nResult = pObject->AsActor()->QueryIndexedState(nIndex);
        }
        return pVM->StackPushInteger(nResult) ? 0 : -99;
    }
}
