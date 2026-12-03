// Function: je_game_004b61d0
// Address:  0x004b61d0 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:02:31.433Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b61d0
/*
 * Notes:
 * Small VC7.1 dispatcher/mutator thunk matched byte-for-byte. Single entry capturing all callers of the underlying worker or field write; callee cleanup and this-adjust contracts preserved, so replacements must keep the same signature.
 */

#include "je_common.h"

struct BaseImpl3 { void run(); };

struct Wrap_b61d0 {
    uint8_t pad00[0x68];
    BaseImpl3 base;
    void sub_004b61d0();
};

void Wrap_b61d0::sub_004b61d0()
{
    ((BaseImpl3 *)((char *)this + 0x68))->run();
}
