// Function: je_game_0041e810
// Address:  0x0041e810 (6 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:09:13.597Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041e810
/*
 * Notes:
 * Purpose: Constant identifier getter in BioWare_GameLogic.cpp (VA 0x0041e810, 6 bytes) that unconditionally returns the 32-bit constant 0x1073 (decimal 4211). In BioWare Aurora/Odyssey game logic hierarchies, 6-byte constant getters adjacent in the binary (see also 0x0041e820) are typically virtual type/class ID, event ID, or RTTI tag accessors overriding a base class method. Struct offsets: None accessed; the function does not dereference ECX or any stack arguments. Calling convention: 32-bit x86 __cdecl (or zero-arg __thiscall where `this` is unused, both ending in a plain `ret`). VC7.1 codegen idioms: Under MSVC .NET 2003 (/O2 /Oy), returning a 32-bit non-zero immediate compiles directly to `mov eax, 0x1073` (5 bytes) followed by `ret` (1 byte) with no prologue or epilogue.
 */

#include "je_common.h"

uint32_t sub_0041e810() {
    return 0x1073;
}
