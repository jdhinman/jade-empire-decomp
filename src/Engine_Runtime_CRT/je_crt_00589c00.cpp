// Function: je_crt_00589c00
// Address:  0x00589c00 (6 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:09:23.603Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00589c00
/*
 * Notes:
 * Purpose: Constant getter in Engine_Runtime_CRT.cpp (VA 0x00589c00, 6 bytes) returning the fixed 32-bit integer constant 0x52 (82 decimal), commonly used in BioWare Aurora/Odyssey classes as a virtual or non-virtual type identifier, tag, or fixed struct/record size.
 * Struct layout: No object pointer or memory accesses are performed; this function is independent of instance fields.
 * Calling convention: 32-bit x86 __cdecl (or zero-arg __thiscall, which produces identical machine code when `this` is unused), returning the 32-bit integer result in EAX via plain `ret`.
 * VC7.1 codegen: Under MSVC .NET 2003 (/O2 /Oy), returning an immediate 32-bit integer constant 0x52 compiles directly to `mov eax, 0x52` (5 bytes) followed by `ret` (1 byte).
 */

#include "je_common.h"

int32_t sub_00589c00() {
    return 0x52;
}
