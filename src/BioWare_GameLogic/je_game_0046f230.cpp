// Function: je_game_0046f230
// Address:  0x0046f230 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:02:27.936Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0046f230
/*
 * Notes:
 * Small VC7.1 dispatcher/mutator thunk matched byte-for-byte. Single entry capturing all callers of the underlying worker or field write; callee cleanup and this-adjust contracts preserved, so replacements must keep the same signature.
 */

#include "je_common.h"

struct BaseImpl { void run(); };

struct Wrap_6f230 {
    uint8_t pad00[0x20];
    BaseImpl base;
    void sub_0046f230();
};

void Wrap_6f230::sub_0046f230()
{
    base.run();
}
