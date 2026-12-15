// Function: je_game_0048a950
// Address:  0x0048a950 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:47:57.366Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048a950
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetModuleTime (BioWare_GameLogic.cpp, VA 0x0048a950, 76 bytes) is an NWScript virtual machine command handler that queries a pair of 32-bit output values from the active module's subsystem and pushes the second output argument onto the VM stack. This __thiscall handler accepts the standard two command-dispatch parameters (int32_t nCommandId, int32_t nParameters, cleaned via ret 0x8) and returns 0 on success or -99 (0xFFFFFF9D, VM stack overflow error code) if the VM stack push fails.
 * 
 * Global and struct layout:
 * - g_pAppManager (VA 0x0076c924): global CAppManager singleton pointer.
 * - CAppManager (+0x9C): CVirtualMachine* m_pVirtualMachine; (+0xA0): CServerExoApp* m_pServerExoApp.
 * - CServerExoApp::GetModule (VA 0x004246d0): __thiscall returning the active CServerModule*.
 * - CServerModule (+0x1C8): CModuleSubsystem* m_pSubsystem.
 * - CModuleSubsystem vtable (+0x38): virtual __thiscall GetTimeValues(int32_t* pnSecond, int32_t* pnFirst), writing two 32-bit values into caller-provided stack addresses.
 * - CVirtualMachine::StackPushInteger (VA 0x006949c0): __thiscall pushing a 32-bit value onto the VM operand stack (type tag 0x4) and returning non-zero on success.
 * 
 * Algorithm & compiler codegen:
 * The handler loads m_pVirtualMachine into ESI and m_pServerExoApp into ECX from g_pAppManager, calls GetModule(), dereferences m_pSubsystem at +0x1C8, and invokes vtable slot +0x38 passing addresses of two uninitialized 4-byte stack locals (&nSecond at [esp+0x8], &nFirst at [esp+0x4]). It then pushes nFirst to the VM stack via StackPushInteger. MSVC 7.1 (/O2) compiles the ternary return (result ? 0 : -99) into a branchless neg/sbb/and 0x63/add 0xFFFFFF9D sequence, matching all 24 instructions exactly.
 */

#include "je_common.h"

class CModuleSubsystem {
public:
    virtual void vfunc00();
    virtual void vfunc04();
    virtual void vfunc08();
    virtual void vfunc0C();
    virtual void vfunc10();
    virtual void vfunc14();
    virtual void vfunc18();
    virtual void vfunc1C();
    virtual void vfunc20();
    virtual void vfunc24();
    virtual void vfunc28();
    virtual void vfunc2C();
    virtual void vfunc30();
    virtual void vfunc34();
    virtual void GetTimeValues(int32_t* pnFirst, int32_t* pnSecond);
};

class CServerModule {
public:
    uint8_t m_pad00[0x1C8];
    CModuleSubsystem* m_pSubsystem;
};

class CServerExoApp {
public:
    CServerModule* GetModule();
};

class CVirtualMachine {
public:
    int32_t StackPushInteger(int32_t nValue);
};

class CAppManager {
public:
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandGetModuleTime(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandGetModuleTime(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CServerModule* pModule = g_pAppManager->m_pServerExoApp->GetModule();
    int32_t nFirst;
    int32_t nSecond;
    pModule->m_pSubsystem->GetTimeValues(&nSecond, &nFirst);
    return pVM->StackPushInteger(nFirst) ? 0 : -99;
}
