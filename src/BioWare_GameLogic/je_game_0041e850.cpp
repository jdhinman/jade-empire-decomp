// Function: je_game_0041e850
// Address:  0x0041e850 (6 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:09:16.567Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041e850
/*
 * Notes:
 * Constant-value accessor in BioWare_GameLogic.cpp (VA 0x0041e850, 6 bytes) that returns the immediate 32-bit integer 0x1072 (4210 decimal) in EAX. Part of the same family of BioWare Odyssey/Aurora game-logic virtual getters (alongside sub_004124c0 returning 0x1068) used to report fixed object/class type identifiers, message IDs, or resource/struct sizes for polymorphic game objects. Uses 32-bit x86 __cdecl or 0-arg __thiscall (plain ret, no stack cleanup). Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2 /Oy, this compiles directly to mov eax, 0x1072; ret.
 */

#include "je_common.h"

uint32_t __cdecl sub_0041e850() {
    return 0x1072;
}
