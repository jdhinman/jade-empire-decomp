// Function: je_crt_00467700
// Address:  0x00467700 (9 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:37:09.317Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00467700
/*
 * Notes:
 * Purpose: Tiny 9-byte stub or default callback in Engine_Runtime_CRT.cpp that accepts one 32-bit stack argument, ignores its value, and unconditionally returns the floating-point constant 1.0f.
 * 
 * Struct offsets & parameters: No struct or class fields are dereferenced (0 offsets accessed). The single 4-byte parameter at [esp+4] is unused by the implementation.
 * 
 * ABI & codegen rationale: Compiled with MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope). Using __stdcall with one 32-bit parameter makes the callee pop 4 bytes via `ret 0x4` (3 bytes). Returning `float` uses x87 ST(0), for which the compiler places 1.0f (0x3f800000) in read-only data and emits `fld DWORD PTR ds:<addr>` (6 bytes). With frame-pointer omission (/Oy) and no local buffers (/GS skipped), no prologue or epilogue is generated.
 * 
 * Edge cases: All caller-supplied inputs (including 0, negative values, or null pointers) are ignored and always yield 1.0f. Callers must match __stdcall cleanup (4 bytes) and ensure at least one free x87 FPU stack slot.
 */

#include "je_common.h"

float __stdcall sub_00467700(int32_t arg)
{
    return 1.0f;
}
