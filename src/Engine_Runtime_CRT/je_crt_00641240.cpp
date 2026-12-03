// Function: je_crt_00641240
// Address:  0x00641240 (88 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:53:04.292Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00641240
/*
 * Notes:
 * Purpose: Guarded 10-argument forwarding wrapper (je_crt_00641240 / sub_00641240 in Engine_Runtime_CRT.cpp) that verifies a sub-object pointer and its readiness/status check before delegating to je_res_0064f9d0. Struct layout: the outer class stores the inner object pointer at offset +0x08 (following two 4-byte fields at +0x00 and +0x04). ABI and codegen rationale: implemented as a C++ non-static member function to obtain implicit __thiscall (ecx = this, callee-cleaned 40-byte stack via ret 0x28 for 10 32-bit arguments). Writing the early-exit guard as `if (!inner || inner->je_res_006554d0() < 1) return 0;` causes MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope) to emit `test ecx, ecx; je` and `cmp eax, 1; jl` jumping to the shared `xor eax, eax; pop esi; ret 0x28` epilogue, and to interleave `eax`/`ecx`/`edx` reloads of the 10 stack parameters before setting `ecx = [esi+0x8]` and calling `je_res_0064f9d0`. Edge cases: null inner pointer at +0x08 or any signed return value less than 1 (0 or negative) from `je_res_006554d0` short-circuits and returns 0 without calling `je_res_0064f9d0`.
 */

#include "je_common.h"

struct CInner00641240 {
    int je_res_006554d0();
    int je_res_0064f9d0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10);
};

struct COuter00641240 {
    int pad0;
    int pad1;
    CInner00641240* inner;
    int sub_00641240(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10);
};

int COuter00641240::sub_00641240(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10) {
    if (!inner || inner->je_res_006554d0() < 1) {
        return 0;
    }
    return inner->je_res_0064f9d0(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10);
}
