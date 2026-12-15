// Function: je_game_00482380
// Address:  0x00482380 (60 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:21:37.271Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00482380
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandSetWorldState (BioWare_GameLogic.cpp, 60 bytes, __thiscall, ret 0x8) is an NWScript virtual machine command handler that pops a single integer argument from the script stack and stores it into the global world-state subsystem.
 * 
 * Parameters (stack, callee-cleaned via `ret 0x8`; `this` in ECX and both command dispatch args are unused):
 * - `nCommandId` (`[esp+0x4]`): `int` NWScript command opcode.
 * - `nParameters` (`[esp+0x8]`): `int` parameter count passed by the VM dispatcher.
 * 
 * Key Global & Struct Offsets:
 * - `g_pGameApp` (VA `0x0076c924`): global `CGameApp*` pointer.
 * - `CGameApp+0x9c`: `m_pVirtualMachine` (`CVirtualMachine*`); `StackPopInteger(int*)` resides at VA `0x006948f0`.
 * - `CGameApp+0xa0`: `m_pWorldState` (`CGameWorldState*`), whose target integer field `m_nScriptStateValue` resides at offset `+0x340`.
 * 
 * Algorithm & Return Values:
 * 1. Allocates a 4-byte stack local `int nValue` (`push ecx`) and calls `g_pGameApp->m_pVirtualMachine->StackPopInteger(&nValue)`.
 * 2. If `StackPopInteger` returns `0` (stack underflow/type mismatch), returns `-100` (`0xffffff9c`, standard Aurora VM command error code).
 * 3. Otherwise reloads `g_pGameApp->m_pWorldState`, stores `nValue` at `+0x340`, and returns `0` (success).
 * 
 * Compiler Codegen Notes:
 * - MSVC 7.1 `/O2` reserves `nValue` via `push ecx` (and cleans it via `pop ecx` on both return paths) rather than `sub esp, 4`, matching all 18 instructions and 60 bytes with stack_delta 0.
 */

class CVirtualMachine {
public:
    int StackPopInteger(int* pValue);
};

struct CGameWorldState {
    unsigned char m_padWorld[0x340];
    int m_nScriptStateValue;
};

struct CGameApp {
    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CGameWorldState* GetWorldState() { return m_pWorldState; }

    unsigned char m_padApp[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameWorldState* m_pWorldState;
};

extern CGameApp* g_pGameApp;

class CVirtualMachineCommands {
public:
    int ExecuteCommandSetWorldState(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::ExecuteCommandSetWorldState(int nCommandId, int nParameters) {
    int nValue;
    if (!g_pGameApp->GetVirtualMachine()->StackPopInteger(&nValue)) {
        return -100;
    }
    g_pGameApp->GetWorldState()->m_nScriptStateValue = nValue;
    return 0;
}
