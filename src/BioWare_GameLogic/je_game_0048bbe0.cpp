// Function: je_game_0048bbe0
// Address:  0x0048bbe0 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:44:07.297Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048bbe0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetCameraPosition (BioWare_GameLogic.cpp) is a NWScript virtual machine command handler that queries the active scene camera position and pushes it as a 3D vector onto the script VM stack.
 * 
 * Parameters and layout:
 * - Implicit `this` in `ECX` (`__thiscall`, 2 unused stack args `int nCommandId`, `int nParameters`, callee cleans 8 bytes via `ret 8`).
 * - Global `g_pAppManager`: pointer to `CAppManager`; offset `+0x9c` holds `CVirtualMachine* m_pVirtualMachine`.
 * 
 * Algorithm and side effects:
 * 1. Caches `CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine` before querying the renderer.
 * 2. Calls `GetMainSceneCameraPosition()`, which resolves the active `"mainscene"`/`"scene"` camera and returns a `Vector3` by value via hidden stack return slot.
 * 3. Pushes the resulting `Vector3` (12 bytes by value) onto the NWScript VM stack via `CVirtualMachine::StackPushVector(Vector3)`.
 * 4. Returns `0` (`VM_SUCCESS`) if the push succeeded, or `-99` (`VM_ERROR_STACK_OVERFLOW`) if it failed.
 * 
 * Codegen:
 * - MSVC 7.1 (`/O2`) allocates a 12-byte local `Vector3` temp (`sub esp, 0xc`), saves `pVM` in `esi` across the `__cdecl` sret call, reuses the 4-byte sret argument slot with `sub esp, 8` to pass the 12-byte `Vector3` by value, and compiles the `0 / -99` return branchlessly (`neg eax; sbb eax, eax; and eax, 0x63; add eax, -99`).
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int StackPushVector(Vector3 vValue);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

extern CAppManager* g_pAppManager;
extern Vector3 GetMainSceneCameraPosition();

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetCameraPosition(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetCameraPosition(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPushVector(GetMainSceneCameraPosition())) {
        return -99;
    }
    return 0;
}
