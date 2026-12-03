// Function: je_game_00419430
// Address:  0x00419430 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:33:18.227Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00419430
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall reset/initialization method (VA 0x00419430, 79 bytes, plain ret with ECX=this and 0 stack arguments) on a 44-byte (0x2c) game logic object, called from je_game_0041d690. Struct offsets: +0x00, +0x04, +0x08, +0x0c, +0x10, +0x14, +0x18, and +0x1c are eight 32-bit fields initialized from eight global/default 32-bit values; +0x20, +0x24, and +0x28 are three 32-bit state/pointer/counter fields cleared to zero. ABI & codegen rationale: under MSVC .NET 2003 (/O2), loading eight globals and storing them sequentially alternates EAX (5-byte A1 encoding) and EDX (6-byte 8B 15 encoding), and scheduling xor eax,eax right before the store to [ecx+0x1c] frees EAX to zero [ecx+0x24], [ecx+0x28], and [ecx+0x20] in that exact source order. Edge cases: no null-this check, no branches, no callee calls, and no exception-handling frames; assumes ECX points to a valid 0x2c-byte instance.
 */

#include "je_common.h"

extern uint32_t g_00;
extern uint32_t g_04;
extern uint32_t g_08;
extern uint32_t g_0c;
extern uint32_t g_10;
extern uint32_t g_14;
extern uint32_t g_18;
extern uint32_t g_1c;

struct GameObj {
    uint32_t f00, f04, f08, f0c;
    uint32_t f10, f14, f18, f1c;
    uint32_t f20, f24, f28;
    void sub_00419430();
};

void GameObj::sub_00419430() {
    f00 = g_00;
    f04 = g_04;
    f08 = g_08;
    f0c = g_0c;
    f10 = g_10;
    f14 = g_14;
    f18 = g_18;
    f1c = g_1c;
    f24 = 0;
    f28 = 0;
    f20 = 0;
}
