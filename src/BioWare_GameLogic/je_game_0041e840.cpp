// Function: je_game_0041e840
// Address:  0x0041e840 (6 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:09:20.140Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041e840
/*
 * Notes:
 * sub_0041e840 (0x0041e840, BioWare_GameLogic.cpp) is a 6-byte constant getter in Jade Empire game logic that unconditionally returns the 32-bit integer constant 0x1071 (4209 decimal), belonging to the same family of consecutive type/class/event identifiers as sub_004124f0 (0x106F). In BioWare Odyssey/Aurora engine hierarchies, 6-byte constant getters are commonly virtual GetTypeId() or GetClassId() overrides where a 0-arg __thiscall ignoring ECX is ABI-identical to 0-arg __cdecl (plain ret). Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2 /Oy, returning 0x1071 compiles directly to mov eax, 0x1071 followed by ret with no frame pointer setup, matching all 6 bytes.
 */

#include "je_common.h"

int __cdecl sub_0041e840() {
    return 0x1071;
}
