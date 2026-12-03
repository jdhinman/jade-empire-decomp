// Function: je_crt_00532130
// Address:  0x00532130 (6 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:09:27.606Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00532130
/*
 * Notes:
 * Constant-returning helper function in Engine_Runtime_CRT.cpp (VA 0x00532130, 6 bytes) using 32-bit x86 __cdecl calling convention (or a zero-argument __thiscall virtual type-id getter, both using plain ret with zero stack cleanup). Unconditionally returns the integer constant 0x2B (decimal 43) in EAX. In Aurora/Odyssey engine subsystems this pattern is frequently used for RTTI-free virtual class/resource type IDs (given /GR- disables C++ RTTI) or fixed buffer/record size queries. Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2 /Oy, returning literal 0x2b compiles directly to mov eax, 0x2b followed by ret with no frame setup.
 */

#include "je_common.h"

int32_t __cdecl sub_00532130() {
    return 0x2b;
}
