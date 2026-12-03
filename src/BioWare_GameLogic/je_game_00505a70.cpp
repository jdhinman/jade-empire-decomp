// Function: je_game_00505a70
// Address:  0x00505a70 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:02:42.843Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00505a70
/*
 * Notes:
 * Small VC7.1 dispatcher/mutator thunk matched byte-for-byte. Single entry capturing all callers of the underlying worker or field write; callee cleanup and this-adjust contracts preserved, so replacements must keep the same signature.
 */

#include "je_common.h"

extern uint32_t g_val_505a70;

uint32_t __stdcall sub_00505a70(uint32_t a, uint32_t b)
{
    return g_val_505a70;
}
