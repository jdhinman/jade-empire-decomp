// Function: je_game_00509000
// Address:  0x00509000 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:18:56.153Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00509000
/*
 * Notes:
 * Purpose: sub_00509000 in BioWare_GameLogic.cpp is a trivial 8-byte accessor or callback stub that ignores all three 32-bit stack arguments and returns a single 32-bit global variable (or static pointer/handle) directly in EAX. Struct & Global Layout: No struct offsets or local stack variables are accessed; the function reads one 4-byte global symbol via direct DS-relative addressing (extern int32_t g_nGlobalStateValue, compiled to A1 <addr> = mov eax, ds:<addr>). ABI & Codegen Rationale: Declared __stdcall with three 32-bit parameters (12 bytes total on the stack) so MSVC .NET 2003 emits ret 0xc (C2 0C 00) for callee stack cleanup while omitting any frame pointer setup under /Oy. Because none of the arguments are referenced, no stack loads are generated and the body compiles to exactly two instructions (8 bytes). Note that a __thiscall member function with three unused stack parameters that ignores ECX produces identical machine code, so __stdcall was chosen to match the reported ABI hint. Edge Cases: Passing zero, negative, or null pointer arguments has no effect on behavior or return value; thread safety depends on atomic 32-bit aligned reads of the underlying global.
 */

#include "je_common.h"

extern int32_t g_nGlobalStateValue;

int32_t __stdcall sub_00509000(int32_t arg0, int32_t arg1, int32_t arg2)
{
    (void)arg0;
    (void)arg1;
    (void)arg2;
    return g_nGlobalStateValue;
}
