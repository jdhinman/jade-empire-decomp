// Function: je_res_0065fcd0
// Address:  0x0065fcd0 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:08:34.691Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065fcd0
/*
 * Notes:
 * Simple 32-bit field accessor in Resource_Scripting.cpp (VA 0x0065fcd0, 4 bytes). Uses 32-bit x86 __thiscall / __fastcall ABI where the object pointer is passed in ECX with zero stack arguments, returning the 32-bit unsigned integer or pointer stored at struct offset +0x38 in EAX and returning with a plain `ret`. Called by runtime/CRT helper routines je_crt_00640db0 and je_crt_00641360 to query a resource or script descriptor handle/state field. Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2 /Ob2 /Oi /Oy, a single member load compiles directly to `mov eax, DWORD PTR [ecx+0x38]; ret` with no stack frame setup.
 */

#include "je_common.h"

struct CScriptResource {
    uint8_t pad00[0x38];
    uint32_t m_nResourceValue;
};

uint32_t __fastcall sub_0065fcd0(const CScriptResource* pResource) {
    return pResource->m_nResourceValue;
}
