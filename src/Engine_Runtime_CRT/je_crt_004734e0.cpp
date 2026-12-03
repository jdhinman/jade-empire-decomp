// Function: je_crt_004734e0
// Address:  0x004734e0 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:02:29.568Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004734e0
/*
 * Notes:
 * Small VC7.1 dispatcher/mutator thunk matched byte-for-byte. Single entry capturing all callers of the underlying worker or field write; callee cleanup and this-adjust contracts preserved, so replacements must keep the same signature.
 */

#include "je_common.h"

extern uint32_t* g_p_4734e0;

uint32_t sub_004734e0()
{
    return *g_p_4734e0;
}
