// Function: je_game_00418700
// Address:  0x00418700 (6 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:08:47.465Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00418700
/*
 * Notes:
 * Constant integer getter in BioWare_GameLogic.cpp at VA 0x00418700 (6 bytes). Uses standard __cdecl (or zero-argument __thiscall virtual method) with plain ret and returns the 32-bit constant 0x1070 (4208 decimal) in EAX. In BioWare Odyssey/Aurora game logic classes, small constant getters like this typically report an object class size (sizeof), serialization record length, or static type/resource identifier via a virtual accessor. Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2 /Oy, returning a 32-bit non-zero immediate emits a 5-byte mov eax, 0x1070 followed by a 1-byte ret with no frame setup or memory accesses.
 */

#include "je_common.h"

uint32_t sub_00418700() {
    return 0x1070;
}
