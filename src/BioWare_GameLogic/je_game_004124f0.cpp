// Function: je_game_004124f0
// Address:  0x004124f0 (6 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:09:04.587Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004124f0
/*
 * Notes:
 * sub_004124f0 (0x004124f0, BioWare_GameLogic.cpp) is a 6-byte constant getter in Jade Empire game logic that unconditionally returns the 32-bit integer constant 0x106F (4207 decimal). In BioWare Odyssey/Aurora engine classes, 6-byte constant-returning methods like this are typically virtual GetTypeId(), GetClassId(), or GetStrRef()/resource-ID overrides (0-arg __thiscall with unused this in ECX is ABI-identical to 0-arg __cdecl, emitting plain ret). Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2 /Oy, returning 0x106F compiles directly to mov eax, 0x106f followed by ret with no stack frame, matching all 6 bytes identically.
 */

#include "je_common.h"

int __cdecl sub_004124f0() {
    return 0x106F;
}
