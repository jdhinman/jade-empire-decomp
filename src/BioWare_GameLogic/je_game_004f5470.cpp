// Function: je_game_004f5470
// Address:  0x004f5470 (6 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:09:36.222Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f5470
/*
 * Notes:
 * Purpose: Constant address accessor in the BioWare GameLogic subsystem (BioWare_GameLogic.cpp). Returns a fixed pointer to a static/global object, singleton instance, or static string/descriptor literal stored in the data or rdata section of the executable.
 * Struct layout: GameLogicSingleton represents the opaque static object whose address is returned; no fields are dereferenced inside this routine.
 * Calling convention: Standard 32-bit x86 __cdecl (also ABI-identical to 0-arg __stdcall or __thiscall ignoring ECX, with zero stack arguments and return value in EAX, plain ret).
 * VC7.1 codegen idioms: Under MSVC .NET 2003 (/O2 /Oy), returning the address of an external/static symbol emits a 5-byte immediate move (mov eax, imm32 with a DIR32 relocation normalized as <addr>) followed by a 1-byte ret, producing a minimal 6-byte leaf function.
 */

#include "je_common.h"

struct GameLogicSingleton {
    uint32_t m_reserved;
};

extern GameLogicSingleton g_gameLogicSingleton;

GameLogicSingleton* __cdecl sub_004f5470() {
    return &g_gameLogicSingleton;
}
