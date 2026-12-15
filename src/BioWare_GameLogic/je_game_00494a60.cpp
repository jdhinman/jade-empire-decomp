// Function: je_game_00494a60
// Address:  0x00494a60 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:21:16.511Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00494a60
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandSetPCAlignment (VA 0x00494a60, 68 B, originally from vmachinecommands.cpp) is the NWScript virtual machine command handler for the deprecated `SetPCAlignment` script command.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX, `__thiscall`, cleans 8 bytes via `ret 0x8`): `CNWVirtualMachineCommands*` (unused in body).
 * - `nCommandId`, `nParameters` (2 stack args, 8 bytes): standard NWScript command handler signature (unused in body).
 * - `g_pClientExoApp` (global `0x76c924`) -> `+0x9c` (`m_pVirtualMachine`): `CVirtualMachine*` accessed via `GetVirtualMachine()`.
 * - `g_pExoBase` (global `0x76c588`) -> `+0x8` (`m_pExoDebug`): `CExoDebug*` accessed via `GetExoDebug()`.
 * 
 * Algorithm & Side Effects:
 * 1. Pops one integer argument (`nAlignment`) from the NWScript VM stack via `CVirtualMachine::StackPopInteger(&nAlignment)` (VA `0x6948f0`).
 * 2. If the stack pop fails (returns 0), returns `-100` (`0xffffff9c`, VM stack underflow error).
 * 3. Otherwise logs/asserts the deprecation message (`"SetPCAlignment Command has been removed! Use Set..."`) via `CExoDebug::Assert(0x5ac5, ".\\vmachinecommands.cpp", ...)` (VA `0x5a3290`, line 23237) and returns `0` (success / no-op).
 * 
 * Codegen Notes:
 * Using inline getters `GetVirtualMachine()` and `GetExoDebug()` (or local pointer temporaries) shifts MSVC 7.1's scratch-register phase so `g_pClientExoApp` and `g_pExoBase` both load into `eax` and `&nAlignment` uses `edx` instead of `eax`, matching all 20 instructions exactly.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int StackPopInteger(int* pOutValue);
};

class CClientExoApp {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;

    CVirtualMachine* GetVirtualMachine() {
        return m_pVirtualMachine;
    }
};

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;

    CExoDebug* GetExoDebug() {
        return m_pExoDebug;
    }
};

extern CClientExoApp* g_pClientExoApp;
extern CExoBase* g_pExoBase;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandSetPCAlignment(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandSetPCAlignment(int nCommandId, int nParameters) {
    int nAlignment;
    if (!g_pClientExoApp->GetVirtualMachine()->StackPopInteger(&nAlignment)) {
        return -100;
    }
    g_pExoBase->GetExoDebug()->Assert(
        0x5ac5,
        ".\\vmachinecommands.cpp",
        "SetPCAlignment Command has been removed! Use SetAlignment instead!"
    );
    return 0;
}
