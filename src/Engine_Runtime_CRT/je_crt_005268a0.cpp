// Function: je_crt_005268a0
// Address:  0x005268a0 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:54:54.896Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005268a0
/*
 * Notes:
 * Simple 32-bit member getter in Engine_Runtime_CRT.cpp at VA 0x005268a0 (4 bytes). Reads a 32-bit integer or pointer field at offset +0x10 from the object pointer passed in ECX and returns it in EAX. In BioWare Odyssey/Aurora C++ code compiled with MSVC .NET 2003 (cl 13.10.3077), zero-argument __thiscall getters pass the implicit this pointer in ECX and return with a plain ret, which is ABI-identical to a single-parameter __fastcall function taking the object pointer in ECX. Under /O2 /Ob2 /Oi /Oy /EHsc- /GR-, MSVC omits the stack frame pointer and emits a direct mov eax, DWORD PTR [ecx+0x10] followed by ret. Called from je_crt_005012e0, je_res_0065c070, and je_game_00693590 across CRT, resource, and gameplay subsystems.
 */

#include "je_common.h"

struct RuntimeObject {
    uint8_t pad00[0x10];
    uint32_t m_value;
};

uint32_t __fastcall sub_005268a0(const RuntimeObject* self) {
    return self->m_value;
}
