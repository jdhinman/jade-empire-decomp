// Function: je_game_0041e820
// Address:  0x0041e820 (6 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:09:38.283Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041e820
/*
 * Notes:
 * Purpose: Constant identifier getter in BioWare_GameLogic.cpp (VA 0x0041e820, 6 bytes) that unconditionally returns the 32-bit constant 0x1074 (decimal 4212), immediately following its sibling constant getter sub_0041e810 (which returns 0x1073). In BioWare Aurora/Odyssey game logic classes, consecutive 6-byte getters returning sequential constants are typically virtual class/type ID or event identifier overrides. Struct offsets: None accessed; neither ECX nor any stack slots are read. Calling convention: 32-bit x86 __cdecl (or zero-argument __thiscall ignoring `this` in ECX, both returning via a single `ret`). VC7.1 codegen idioms: Under MSVC .NET 2003 (/O2 /Oy), returning a 32-bit immediate compiles directly to `mov eax, 0x1074` (5 bytes) followed by `ret` (1 byte) with full frame-pointer omission.
 */

#include "je_common.h"

uint32_t sub_0041e820() {
    return 0x1074;
}
