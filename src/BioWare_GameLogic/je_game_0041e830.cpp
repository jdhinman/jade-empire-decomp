// Function: je_game_0041e830
// Address:  0x0041e830 (6 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:09:00.968Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041e830
/*
 * Notes:
 * Constant integer getter in BioWare_GameLogic.cpp at VA 0x0041e830 (6 bytes). Uses standard __cdecl (or zero-argument __thiscall virtual method) with plain ret and returns the 32-bit constant 0x106e (4206 decimal) in EAX. Paired with neighboring BioWare game logic getters (such as sub_00418700 returning 0x1070), these small virtual accessors typically return a static class/object type identifier, event/message opcode, or serialized record size. Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2 /Oy, returning a 32-bit immediate compiles directly to mov eax, 0x106e followed by ret without stack frame setup or memory reads.
 */

#include "je_common.h"

uint32_t sub_0041e830() {
    return 0x106e;
}
