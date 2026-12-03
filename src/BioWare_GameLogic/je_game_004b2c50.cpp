// Function: je_game_004b2c50
// Address:  0x004b2c50 (6 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:08:58.837Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b2c50
/*
 * Notes:
 * Global address or singleton accessor in BioWare_GameLogic.cpp (VA 0x004b2c50, 6 bytes) using the 32-bit x86 __cdecl (or zero-argument __thiscall) calling convention with no callee-cleaned stack arguments. It loads the immediate relocated address of a static/global data object or string literal into EAX (mov eax, <addr>) and immediately returns (ret). Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2 /Ob2 /Oy, returning the address of an extern global variable emits the exact 6-byte sequence (5-byte mov eax, imm32 relocation plus 1-byte ret) with no stack frame or struct field accesses.
 */

#include "je_common.h"

extern uint32_t g_gameLogicGlobal;

void* __cdecl sub_004b2c50() {
    return &g_gameLogicGlobal;
}
