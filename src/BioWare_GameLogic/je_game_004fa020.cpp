// Function: je_game_004fa020
// Address:  0x004fa020 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:54:54.464Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004fa020
/*
 * Notes:
 * BioWare_GameLogic.cpp (VA 0x004fa020, 4 bytes): Trivial accessor returning a pointer to an embedded sub-object or field located at offset 0x60 inside the receiver object. In 32-bit x86 MSVC .NET 2003 (cl.exe 13.10.3077), a zero-argument __thiscall member getter receives `this` in ECX and returns a pointer in EAX; declaring a free __fastcall function with a single pointer parameter produces identical register allocation and ABI (`lea eax, [ecx+0x60]; ret`). Modders inspecting game-logic entity state can use this accessor to locate the 0x60-offset embedded component (such as a stats block, position/transform sub-struct, or string/list container) without hardcoding raw pointer arithmetic.
 */

#include "je_common.h"

struct GameObjectState {
    uint8_t pad00[0x60];
    uint32_t m_subObject;
};

void* __fastcall sub_004fa020(GameObjectState* self) {
    return &self->m_subObject;
}
