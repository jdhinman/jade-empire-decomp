// Function: je_game_004909d0
// Address:  0x004909d0 (222 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:41:50.084Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004909d0
/*
 * Notes:
 * Implements the NWScript virtual machine `PrintObject` debugging command (`CNWVirtualMachineCommands::ExecuteCommandPrintObject`, `BioWare_GameLogic.cpp`, `__thiscall`, `ret 0x8`), exact structural twin of `ExecuteCommandPrintInteger` (`0x004907c0`).
 * 
 * Parameters (`__thiscall`):
 * - `this` (`ECX`), `nCommandId`, `nParameters`: standard VM command dispatch signature (unused).
 * - VM stack inputs popped in order: `uint32_t oidTarget` (`[esp+0x4]`, via `StackPopObject` at `0x00694ca0`) and `int bPrependLabel` (`[esp+0x8]`, via `StackPopInteger` at `0x006948f0`).
 * 
 * Key globals & structs:
 * - `g_pAppManager` (`0x0076c924`): holds `CVirtualMachine*` at `+0x9c`.
 * - `g_pExoBase` (`0x0076c588`): holds `CExoDebug* m_pDebug` at `+0x08`.
 * - `g_nScriptLogChannel` (`0x0070fa14`): read-only script log channel passed to the two release-build `CExoDebug` flush stubs (`0x0059f580`, `ret 0x8`, and `0x0059f310`, `ret 0x4`).
 * 
 * Algorithm & side effects:
 * 1. Caches `pVM = g_pAppManager->m_pVirtualMachine` in `ESI` and pops `oidTarget` and `bPrependLabel`; returns `-100` (`0xffffff9c`) immediately on underflow.
 * 2. If `bPrependLabel == 1`, logs `"PRINTOBJECT: %x\n"` with `oidTarget` via varargs `CExoDebug::WriteToLogFile` (`0x00654070`), calls `FlushChannel(pDebug, g_nScriptLogChannel)` and `FlushLog(g_nScriptLogChannel)`, and returns `0`.
 * 3. Otherwise logs `"%x\n"` with `oidTarget`, executes the same flush calls, and returns `0`.
 * 
 * Compiler codegen notes:
 * - Separate `!StackPopObject` / `!StackPopInteger` checks keep the `-100` early return inline before `bPrependLabel == 1`, and the 2-arg `__thiscall` signature on `FlushChannel` matches all 68 instructions verbatim.
 */

struct CExoDebug {
    void WriteToLogFile(const char* pszFormat, ...);
    void FlushChannel(CExoDebug* pSelf, int nChannel);
    void FlushLog(int nChannel);
};

struct CExoBase {
    uint8_t m_aPad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;
extern int g_nScriptLogChannel;

struct CVirtualMachine {
    int StackPopObject(uint32_t* pOutObjectId);
    int StackPopInteger(int* pOutVal);
};

struct CExoApp {
    uint8_t m_aPad00[0x9c];
    CVirtualMachine* m_pVirtualMachine; // +0x9c
};

extern CExoApp* g_pAppManager;

struct CNWVirtualMachineCommands {
    int ExecuteCommandPrintObject(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandPrintObject(int nCommandId, int nParameters)
{
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int bPrependLabel;
    uint32_t oidTarget;

    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&bPrependLabel)) {
        return -100;
    }

    if (bPrependLabel == 1) {
        g_pExoBase->m_pDebug->WriteToLogFile("PRINTOBJECT: %x\n", oidTarget);
        g_pExoBase->m_pDebug->FlushChannel(g_pExoBase->m_pDebug, g_nScriptLogChannel);
        g_pExoBase->m_pDebug->FlushLog(g_nScriptLogChannel);
        return 0;
    }

    g_pExoBase->m_pDebug->WriteToLogFile("%x\n", oidTarget);
    g_pExoBase->m_pDebug->FlushChannel(g_pExoBase->m_pDebug, g_nScriptLogChannel);
    g_pExoBase->m_pDebug->FlushLog(g_nScriptLogChannel);
    return 0;
}
