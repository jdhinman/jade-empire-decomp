// Function: je_crt_004ffa10
// Address:  0x004ffa10 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:02:40.653Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ffa10
/*
 * Notes:
 * Small VC7.1 dispatcher/mutator thunk matched byte-for-byte. Single entry capturing all callers of the underlying worker or field write; callee cleanup and this-adjust contracts preserved, so replacements must keep the same signature.
 */

#include "je_common.h"

struct S_4ffa10 {
    uint8_t raw[0x50];
    void sub_004ffa10();
};

void S_4ffa10::sub_004ffa10()
{
    *(uint32_t *)(raw + 0x4c) = 0;
}
