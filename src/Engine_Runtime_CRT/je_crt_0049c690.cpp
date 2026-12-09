// Function: je_crt_0049c690
// Address:  0x0049c690 (140 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:32:55.797Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0049c690
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandSetObjectProperty implements an NWScript virtual machine command handler that pops a target object ID and float value from the VM stack, resolves the game object, and updates object property 0x59 with a default duration of 2.0f.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CNWVirtualMachineCommands*` (unused in this handler).
 * - `nCommandID` (stack arg 1) and `nNumParams` (stack arg 2): standard NWScript command dispatch arguments (`ret 0x8`).
 * - `g_pGameApp`: global application singleton holding `CVirtualMachine* m_pVirtualMachine` at offset `+0x9C` and `CObjectManager* m_pObjectManager` at offset `+0xA0`, accessed via inline getters.
 * - Local 12-byte stack frame: `uint32_t nObjectID` at `[esp+0x0]` (default `0xFFFFFFFF`), `float fValue` at `[esp+0x4]` (default `0.0f`), and a 4-byte `const int&` conversion temporary at `[esp+0x8]`.
 * 
 * Algorithm and Side Effects:
 * 1. Pops `nObjectID` via `StackPopObject(&nObjectID)` and `fValue` via `StackPopFloat(&fValue)`. If either pop fails, returns `-100` (`0xFFFFFF9C`, VM stack underflow error).
 * 2. Resolves `pObject = g_pGameApp->GetObjectManager()->GetObjectByID(nObjectID)`.
 * 3. If `pObject` is non-null, calls `pObject->SetProperty(0x59, fValue, -1, 2.0f)` (`0x40000000` IEEE-754 float bits for `2.0f`).
 * 4. Returns `0` (success) whether or not the object lookup resolved.
 * 
 * Compiler Notes:
 * Combining both stack-pop failure checks into a single `||` guard places the shared `return -100` epilogue at the tail of the function, while inline `GetVM()`/`GetObjectManager()` accessors align MSVC 7.1 `/O2` scratch register allocation to `eax`/`edx`/`ecx` across all 39 instructions.
 */

#include "je_common.h"

struct CVirtualMachine {
    int StackPopObject(uint32_t* pObjectID);
    int StackPopFloat(float* pValue);
};

struct CGameObject {
    void SetProperty(int nPropertyID, float fValue, int nFlags, float fDuration);
};

struct CObjectManager {
    CGameObject* GetObjectByID(const int& nObjectID);
};

struct CGameApp {
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CObjectManager* m_pObjectManager;

    CVirtualMachine* GetVM() { return m_pVirtualMachine; }
    CObjectManager* GetObjectManager() { return m_pObjectManager; }
};

extern CGameApp* g_pGameApp;

struct CNWVirtualMachineCommands {
    int ExecuteCommandSetObjectProperty(int nCommandID, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandSetObjectProperty(int nCommandID, int nNumParams) {
    float fValue = 0.0f;
    uint32_t nObjectID = 0xFFFFFFFF;

    if (!g_pGameApp->GetVM()->StackPopObject(&nObjectID) ||
        !g_pGameApp->GetVM()->StackPopFloat(&fValue)) {
        return -100;
    }

    CGameObject* pObject = g_pGameApp->GetObjectManager()->GetObjectByID(nObjectID);
    if (pObject != 0) {
        pObject->SetProperty(0x59, fValue, -1, 2.0f);
    }

    return 0;
}
