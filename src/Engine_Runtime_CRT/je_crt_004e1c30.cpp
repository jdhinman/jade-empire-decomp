// Function: je_crt_004e1c30
// Address:  0x004e1c30 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:02:32.941Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e1c30
/*
 * Notes:
 * Small VC7.1 dispatcher/mutator thunk matched byte-for-byte. Single entry capturing all callers of the underlying worker or field write; callee cleanup and this-adjust contracts preserved, so replacements must keep the same signature.
 */

#include "je_common.h"

struct S_4e1c30 {
    uint8_t raw[8];
    void sub_004e1c30();
};

void S_4e1c30::sub_004e1c30()
{
    *(uint32_t *)(raw + 0x4) = 0;
}
