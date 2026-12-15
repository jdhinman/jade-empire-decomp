// Function: je_game_0048a420
// Address:  0x0048a420 (71 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:54:58.569Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048a420
/*
 * Notes:
 * NWScript virtual machine command handler (`CNWVirtualMachineCommands::ExecuteCommandGetDisplayScale`) in `BioWare_GameLogic.cpp` that queries a renderer floating-point display metric and pushes it onto the script VM stack.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): `CNWVirtualMachineCommands*` (unused in body).
 * - `nCommandId` (`[esp+4]`) and `nParameters` (`[esp+8]`): standard NWScript VM command dispatcher arguments (`ret 0x8`).
 * - `g_pAppManager`: global `CAppManager*` with `CVirtualMachine* m_pVirtualMachine` at `+0x9c` and `CServerExoApp* m_pServerExoApp` at `+0xa0`.
 * - `CServerModule`: returned by `CServerExoApp::GetActiveModule()`, holding `CRenderDeviceHolder* m_pRenderHolder` at `+0x1c8` (virtual `PrepareDisplay()` at vtable `+0x04`, slot 1).
 * 
 * Algorithm & Edge Cases:
 * Caches `pVM = g_pAppManager->m_pVirtualMachine`, fetches the active module via `GetActiveModule()`, invokes `m_pRenderHolder->PrepareDisplay()`, reads the float via `CAuroraRenderer::GetDisplayScale()`, and pushes it with `pVM->StackPushFloat(fValue)`. Returns `0` on success or `-99` (`0xffffff9d`, VM stack overflow error) on failure.
 * 
 * Compiler Codegen:
 * Compiled as `__thiscall` (`ret 0x8`), allocating a 4-byte `float` slot (`push ecx`), saving `pVM` in `esi`, spilling `st(0)` via `fstp DWORD PTR [esp+0x4]`, and folding the boolean return into branchless `neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d`.
 */

#include "je_common.h"

class CAuroraRenderer {
public:
    static float GetDisplayScale();
};

class CRenderDeviceHolder {
public:
    virtual void VFunc00() {}
    virtual void PrepareDisplay() = 0;
};

class CServerModule {
public:
    unsigned char m_pad00[0x1c8];
    CRenderDeviceHolder* m_pRenderHolder;
};

class CServerExoApp {
public:
    CServerModule* GetActiveModule();
};

class CVirtualMachine {
public:
    int StackPushFloat(float fValue);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetDisplayScale(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetDisplayScale(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CServerModule* pMod = g_pAppManager->m_pServerExoApp->GetActiveModule();
    pMod->m_pRenderHolder->PrepareDisplay();
    float fValue = CAuroraRenderer::GetDisplayScale();
    if (!pVM->StackPushFloat(fValue)) {
        return -99;
    }
    return 0;
}
