// Function: je_game_0048a7e0
// Address:  0x0048a7e0 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:48:00.281Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048a7e0
/*
 * Notes:
 * Subsystem & Role:
 * `CNWVirtualMachineCommands::ExecuteCommandGetAreaPrimaryState` is an NWScript virtual machine command handler in `BioWare_GameLogic.cpp` registered in the command dispatch table. It queries the active module's state interface for a pair of integer state values and pushes the primary integer onto the NWScript VM stack as the script return value.
 * 
 * Parameters & Key Offsets:
 * - `__thiscall` command handler taking `(int nCommandId, int nParameters)` (callee cleans 8 bytes via `ret 0x8`; both arguments are unused in this getter).
 * - Reads the global `CExoAppManager* g_pExoAppManager` (`0x76c924`), caching `CVirtualMachine*` at `+0x9C` and accessing `CGameAppHost*` at `+0xA0`.
 * - Invokes `CGameAppHost::GetActiveModuleContext()` (`0x4246d0`), dereferences `CAreaStateInterface*` at offset `+0x1C8`, and calls virtual slot 14 (`vtable +0x38`, `GetStatePair(int*, int*)`).
 * - Pushes the first output integer via `CVirtualMachine::StackPushInteger(int)` (`0x6949c0`).
 * 
 * Algorithm, Edge Cases & Codegen:
 * - Returns `0` on success or `-99` (`0xFFFFFF9D`, NWScript VM stack overflow/push failure) if `StackPushInteger` returns 0. The second output value (`nSecondaryValue`) is discarded by this command (a sibling command at `0x48a830` calls the same vtable slot `+0x38` for a companion query).
 * - Caching `CVirtualMachine*` in a local variable before calling `GetActiveModuleContext()` causes MSVC 7.1 `/O2` to preserve it in `esi` across both calls and allocate the two stack locals at `[esp+0x4]` and `[esp+0x8]`. The boolean return check compiles branchlessly to `neg eax; sbb eax, eax; and eax, 0x63; add eax, -99`.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int StackPushInteger(int nValue);
};

class CAreaStateInterface {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc01() = 0;
    virtual void VFunc02() = 0;
    virtual void VFunc03() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc05() = 0;
    virtual void VFunc06() = 0;
    virtual void VFunc07() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc09() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc11() = 0;
    virtual void VFunc12() = 0;
    virtual void VFunc13() = 0;
    virtual void GetStatePair(int* pPrimaryValue, int* pSecondaryValue) = 0;
};

class CActiveModuleContext {
public:
    unsigned char m_pad00[0x1C8];
    CAreaStateInterface* m_pStateInterface;
};

class CGameAppHost {
public:
    CActiveModuleContext* GetActiveModuleContext();
};

class CExoAppManager {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CGameAppHost* m_pGameAppHost;
};

extern CExoAppManager* g_pExoAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetAreaPrimaryState(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetAreaPrimaryState(int nCommandId, int nParameters) {
    (void)nCommandId;
    (void)nParameters;

    int nPrimaryValue;
    int nSecondaryValue;

    CVirtualMachine* pVM = g_pExoAppManager->m_pVirtualMachine;
    CActiveModuleContext* pContext = g_pExoAppManager->m_pGameAppHost->GetActiveModuleContext();
    pContext->m_pStateInterface->GetStatePair(&nPrimaryValue, &nSecondaryValue);

    if (!pVM->StackPushInteger(nPrimaryValue)) {
        return -99;
    }
    return 0;
}
