// Function: je_game_004914e0
// Address:  0x004914e0 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:13:46.327Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004914e0
/*
 * Notes:
 * CSWVirtualMachineCommands::ExecuteCommandSetTimeScale(int nCommandId, int nParameters) is an NWScript virtual machine command handler in the BioWare Aurora/Odyssey engine game logic subsystem. It allows scripts to adjust the server's time-scale / slow-motion factor and mode.
 * 
 * Using the __thiscall convention (two unused 32-bit stack parameters, ret 0x8), the handler reads the CVirtualMachine pointer from the global CAppManager instance at +0x9c and caches it in ESI. It then pops two arguments from the NWScript VM stack into an 8-byte local stack frame: first a float scale factor (fScale at [esp+0x8]) via CVirtualMachine::StackPopFloat(float*), and second an integer mode flag (nMode at [esp+0x4]) via CVirtualMachine::StackPopInteger(int*). If either pop fails (stack underflow or type mismatch), the handler immediately returns -100 (0xffffff9c, VM_ERROR_STACK_UNDERFLOW).
 * 
 * When both pops succeed, the handler reloads the global CAppManager pointer, dereferences CServerExoApp* at +0xa0, calls CServerExoApp::SetTimeScale(fScale, nMode), and returns 0 (VM_ERROR_NONE). Under MSVC 7.1 /O2 /Oy, writing two separate early-return if statements (rather than a single combined || condition) causes the compiler to place the shared -100 error epilogue inline immediately after the second branch, matching the exact block layout and 31-instruction sequence of the binary.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int StackPopInteger(int* pOutValue);
    int StackPopFloat(float* pOutValue);
};

class CServerExoApp {
public:
    void SetTimeScale(float fScale, int nMode);
};

class CAppManager {
public:
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CSWVirtualMachineCommands {
public:
    int ExecuteCommandSetTimeScale(int nCommandId, int nParameters);
};

int CSWVirtualMachineCommands::ExecuteCommandSetTimeScale(int nCommandId, int nParameters)
{
    int nMode;
    float fScale;

    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopFloat(&fScale)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nMode)) {
        return -100;
    }

    g_pAppManager->m_pServerExoApp->SetTimeScale(fScale, nMode);
    return 0;
}
