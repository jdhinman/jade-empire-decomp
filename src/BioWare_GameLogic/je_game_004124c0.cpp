// Function: je_game_004124c0
// Address:  0x004124c0 (6 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:08:56.464Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004124c0
/*
 * Notes:
 * Constant-value accessor in BioWare_GameLogic.cpp (VA 0x004124c0, 6 bytes) that returns the immediate 32-bit integer 0x1068 (4200 decimal) in EAX. Commonly used in BioWare Odyssey/Aurora engine classes for virtual GetObjectSize(), GetClassId(), or static type/tag queries where a derived class overrides a base virtual getter to report its fixed instance size (0x1068 bytes) or type identifier. Uses 32-bit x86 __cdecl or 0-arg __thiscall (plain ret, no stack cleanup). Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2 /Oy, the function compiles directly to mov eax, 0x1068; ret.
 */

#include "je_common.h"

uint32_t __cdecl sub_004124c0() {
    return 0x1068;
}
