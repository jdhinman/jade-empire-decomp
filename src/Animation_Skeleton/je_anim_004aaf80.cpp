// Function: je_anim_004aaf80
// Address:  0x004aaf80 (5 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:08:43.279Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004aaf80
/*
 * Notes:
 * Purpose: Stub or default no-op implementation in Animation_Skeleton.cpp (VA 0x004aaf80, 5 bytes) that unconditionally returns 0 (false / NULL / S_OK) while cleaning 12 bytes (three 32-bit arguments) from the caller stack. Struct offsets: None accessed; all three stack parameters are unused, typical of a base-class virtual stub or unimplemented animation skeleton callback in the Odyssey/Aurora engine. Calling convention: 32-bit x86 __stdcall (or equivalently a __thiscall member method whose `this` pointer in ECX is ignored) with 3 DWORD stack arguments cleaned via `ret 0xc`. VC7.1 codegen idioms: Under MSVC .NET 2003 (/O2 /Oy), returning constant zero compiles directly to `xor eax, eax` (2 bytes) followed by `ret 0xc` (3 bytes) with full frame-pointer omission and no stack frame setup.
 */

#include "je_common.h"

int __stdcall sub_004aaf80(int skeletonArg, int nodeArg, int flags) {
    (void)skeletonArg;
    (void)nodeArg;
    (void)flags;
    return 0;
}
