// Function: je_game_004907c0
// Address:  0x004907c0 (222 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:41:14.957Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004907c0
/*
 * Notes:
 * Implements the NWScript virtual machine `PrintInteger` debugging command (`CNWVirtualMachineCommands::ExecuteCommandPrintInteger`, `BioWare_GameLogic.cpp`, `__thiscall`, `ret 0x8`).
 * 
 * Parameters (`__thiscall`):
 * - `this` (`ECX`), `nCommandId`, `nParameters`: standard VM command dispatch signature (unused).
 * - VM stack inputs popped in order: `int nValue` (`[esp+0x4]`) and `int bPrependLabel` (`[esp+0x8]`) via `CVirtualMachine::StackPopInteger` (`0x006948f0`).
 * 
 * Key globals & structs:
 * - `g_pAppManager` (`0x0076c924`): holds `CVirtualMachine*` at `+0x9c`.
 * - `g_pExoBase` (`0x0076c588`): holds `CExoDebug* m_pDebug` at `+0x08`.
 * - `g_nScriptLogChannel` (`0x0070fa14`): read-only script log channel identifier passed to the two debug flush stubs (`0x0059f580`, `ret 0x8`, and `0x0059f310`, `ret 0x4`).
 * 
 * Algorithm & side effects:
 * 1. Caches `pVM = g_pAppManager->m_pVirtualMachine` in `ESI` and pops `nValue` then `bPrependLabel`. If either pop fails, returns `-100` (`0xffffff9c`) immediately.
 * 2. When `bPrependLabel == 1`, writes `"PRINTINTEGER: %d\n"` with `nValue` via varargs `CExoDebug::WriteToLogFile` (`0x00654070`, `__cdecl`, `add esp, 0xc`), calls `FlushChannel(pDebug, g_nScriptLogChannel)` (`0x0059f580`) and `FlushLog(g_nScriptLogChannel)` (`0x0059f310`), and returns `0`.
 * 3. Otherwise writes `"%d\n"` with `nValue`, executes the same two debug flush calls, and returns `0`.
 * 
 * Compiler codegen notes:
 * - Separating the two `!StackPopInteger` guards keeps the `-100` early return inline between the pops and the `bPrependLabel == 1` branch, while declaring `FlushChannel` as a 2-arg `__thiscall` method matches the exact register-reuse order (`eax = g_pExoBase; edx = g_nScriptLogChannel; ecx = [eax+0x8]; push edx; push ecx`).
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
    int StackPopInteger(int* pOutVal);
};

struct CExoApp {
    uint8_t m_aPad00[0x9c];
    CVirtualMachine* m_pVirtualMachine; // +0x9c
};

extern CExoApp* g_pAppManager;

struct CNWVirtualMachineCommands {
    int ExecuteCommandPrintInteger(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandPrintInteger(int nCommandId, int nParameters)
{
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int bPrependLabel;
    int nValue;

    if (!pVM->StackPopInteger(&nValue)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&bPrependLabel)) {
        return -100;
    }

    if (bPrependLabel == 1) {
        g_pExoBase->m_pDebug->WriteToLogFile("PRINTINTEGER: %d\n", nValue);
        g_pExoBase->m_pDebug->FlushChannel(g_pExoBase->m_pDebug, g_nScriptLogChannel);
        g_pExoBase->m_pDebug->FlushLog(g_nScriptLogChannel);
        return 0;
    }

    g_pExoBase->m_pDebug->WriteToLogFile("%d\n", nValue);
    g_pExoBase->m_pDebug->FlushChannel(g_pExoBase->m_pDebug, g_nScriptLogChannel);
    g_pExoBase->m_pDebug->FlushLog(g_nScriptLogChannel);
    return 0;
}
