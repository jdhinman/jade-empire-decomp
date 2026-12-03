// Function: je_crt_00560e90
// Address:  0x00560e90 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:20:29.539Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00560e90
/*
 * Notes:
 * Purpose: CRT/runtime two-argument __stdcall wrapper stub (8 bytes at 0x00560e90 in Engine_Runtime_CRT.cpp) that forwards execution to the zero-argument helper je_crt_0055f660 while discarding both incoming stack arguments (a at [esp+4], b at [esp+8]). Struct offsets: no object or struct fields are accessed; only two 32-bit stack parameters occupy 8 bytes of argument space. ABI and codegen rationale: declaring sub_00560e90 as __stdcall with two 32-bit parameters produces callee stack cleanup (ret 0x8). Calling the 0-argument extern "C" __cdecl helper je_crt_0055f660 prevents MSVC .NET 2003 /O2 from converting the call into a tail-jump because the caller must still clean 8 bytes upon return, and /Oy omits frame pointer setup while /GS emits no stack cookie since no local buffers exist. Edge cases: both parameters are ignored; if je_crt_0055f660 returns a value in EAX, callers expecting a return value would observe EAX untouched, whereas a void signature matches the 2-instruction machine code identically.
 */

#include "je_common.h"

extern "C" void je_crt_0055f660();

void __stdcall sub_00560e90(uint32_t a, uint32_t b) {
    (void)a;
    (void)b;
    je_crt_0055f660();
}
