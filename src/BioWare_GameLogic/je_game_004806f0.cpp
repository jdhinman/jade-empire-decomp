// Function: je_game_004806f0
// Address:  0x004806f0 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:05:07.852Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004806f0
/*
 * Notes:
 * Script command handler `CGameScriptCommands::ExecuteShutdownCommand(int nCommandId, int nParamCount)` (`0x004806f0`) in `BioWare_GameLogic.cpp`, serving as a zero-parameter NWScript/Aurora command wrapper that tears down a global game subsystem singleton.
 * 
 * ABI and parameters: `__thiscall` command handler (`ret 0x8`) following the standard BioWare script-command dispatch signature `(int nCommandId, int nParamCount)`. Neither `this` (`ecx`) nor the two stack arguments are read; both stack arguments are cleaned by the callee on return. Returns `0` (`eax = 0`, indicating successful script command execution).
 * 
 * Algorithm and side effects: Unconditionally calls `ShutdownGameSubsystem()` (`0x004aa760`), which destroys and frees the global subsystem instance stored at `0x76c968` if non-null and zeroes both `0x76c968` and `0x76c964`, then returns `0`. Safe to invoke repeatedly because the callee null-checks the singleton pointer before destruction.
 * 
 * Codegen details: Under MSVC 7.1 `/O2`, compiles to a minimal 3-instruction, 10-byte sequence (`call`, `xor eax, eax`, `ret 0x8`) with no stack frame or callee-saved register spills.
 */

#include "je_common.h"

extern "C" void ShutdownGameSubsystem();

class CGameScriptCommands {
public:
    int ExecuteShutdownCommand(int nCommandId, int nParamCount);
};

int CGameScriptCommands::ExecuteShutdownCommand(int nCommandId, int nParamCount) {
    ShutdownGameSubsystem();
    return 0;
}
