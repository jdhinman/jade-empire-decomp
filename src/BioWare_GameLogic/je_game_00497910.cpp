// Function: je_game_00497910
// Address:  0x00497910 (160 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:57:42.797Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00497910
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetPlaceableFlag implements an NWScript virtual machine command handler that pops an object ID and integer property index, queries the resolved placeable object via virtual downcast (vtable `+0x3C`), and pushes the integer result onto the VM stack.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CNWVirtualMachineCommands*` (unused in this handler).
 * - `nCommandID` and `nNumParams`: standard NWScript command dispatch arguments (`ret 0x8`).
 * - `g_pGameApp`: global application singleton holding `CVirtualMachine* m_pVirtualMachine` (`+0x9C`) and `CObjectManager* m_pObjectManager` (`+0xA0`, accessed via inline `GetObjectManager()`).
 * - `CGameObject`: polymorphic base exposing virtual `AsPlaceable()` at vtable `+0x3C` (slot 15), returning `CPlaceableObject*` (`GetPropertyFlag(int)`).
 * - Local 12-byte stack frame (`sub esp, 0xc`): `uint32_t nObjectID` at `[esp+0x10]`, `const int&` conversion temp at `[esp+0x14]`, and `int nProperty` at `[esp+0x18]`.
 * 
 * Algorithm and Side Effects:
 * 1. Caches `pVM = g_pGameApp->m_pVirtualMachine` and initializes `nError = 0` and `nResult = 0`.
 * 2. Unconditionally invokes both `bPoppedObj = pVM->StackPopObject(&nObjectID)` and `bPoppedProp = pVM->StackPopInteger(&nProperty)`.
 * 3. If both succeeded, resolves `pObject = g_pGameApp->GetObjectManager()->GetObjectByID(nObjectID)` and, if `pObject != 0 && pObject->AsPlaceable() != 0`, sets `nResult = pObject->AsPlaceable()->GetPropertyFlag(nProperty)`. Otherwise sets `nError = -100` (`0xFFFFFF9C`).
 * 4. Always calls `pVM->StackPushInteger(nResult)`, returning `-99` (`0xFFFFFF9D`) on push failure or `nError` otherwise.
 * 
 * Compiler Notes:
 * Evaluating both pops into local ints before branching reproduces the non-short-circuited `StackPopObject`/`StackPopInteger` sequence, while inline `GetObjectManager()` aligns the `ecx`/`edx` scratch register phase across all 60 instructions.
 */

#include "je_common.h"

struct CVirtualMachine {
    int StackPopObject(uint32_t* pObjectID);
    int StackPopInteger(int* pValue);
    int StackPushInteger(int nValue);
};

struct CPlaceableObject {
    int GetPropertyFlag(int nProperty);
};

struct CGameObject {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14();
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
    int ExecuteCommandGetPlaceableFlag(int nCommandID, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandGetPlaceableFlag(int nCommandID, int nNumParams) {
    CVirtualMachine* pVM = g_pGameApp->m_pVirtualMachine;
    int nProperty;
    uint32_t nObjectID;
    int nError = 0;
    int nResult = 0;

    int bPoppedObj = pVM->StackPopObject(&nObjectID);
    int bPoppedProp = pVM->StackPopInteger(&nProperty);

    if (bPoppedObj && bPoppedProp) {
        CGameObject* pObject = g_pGameApp->GetObjectManager()->GetObjectByID(nObjectID);
        if (pObject != 0 && pObject->AsPlaceable() != 0) {
            nResult = pObject->AsPlaceable()->GetPropertyFlag(nProperty);
        }
    } else {
        nError = -100;
    }

    if (!pVM->StackPushInteger(nResult)) {
        return -99;
    }
    return nError;
}
