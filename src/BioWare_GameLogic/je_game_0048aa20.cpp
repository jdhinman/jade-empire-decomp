// Function: je_game_0048aa20
// Address:  0x0048aa20 (5 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:08:16.839Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048aa20
/*
 * Notes:
 * Stub or default virtual method implementation in BioWare_GameLogic.cpp at VA 0x0048aa20 (5 bytes). Uses callee-cleanup calling convention (__stdcall or __thiscall with two 32-bit stack parameters, cleaning 8 bytes via ret 0x8) and unconditionally returns 0 (NULL / FALSE / zero integer) in EAX. Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2 /Oy, returning constant zero compiles directly to xor eax, eax followed by ret 0x8 with no frame pointer setup. Commonly serves as a base-class default virtual handler or COM/callback stub (called from CRT/runtime dispatchers je_crt_004a3a40, je_crt_00550950, and je_crt_00550f30). No struct fields or global state are accessed.
 */

#include "je_common.h"

int32_t __stdcall sub_0048aa20(int32_t firstArg, int32_t secondArg) {
    (void)firstArg;
    (void)secondArg;
    return 0;
}
