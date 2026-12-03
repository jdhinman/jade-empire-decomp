// Function: je_crt_004f6910
// Address:  0x004f6910 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:54:56.488Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f6910
/*
 * Notes:
 * RuntimeObject member address accessor at VA 0x004f6910 in Engine_Runtime_CRT.cpp. Takes an object pointer in ECX (__thiscall / __fastcall with zero stack arguments) and returns a pointer to the embedded subobject or field located at byte offset +0x68. Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2 /Oy, returning the address of a struct member at a fixed positive offset from ECX compiles directly to a single 3-byte lea eax, [ecx+0x68] followed by ret (4 bytes total), with no stack frame or null check. Commonly generated for inline accessor methods or virtual-free subobject getters in the BioWare Odyssey/Aurora runtime.
 */

#include "je_common.h"

struct RuntimeObject {
    uint8_t pad00[0x68];
    uint32_t m_field68;
};

void* __fastcall sub_004f6910(RuntimeObject* self) {
    return &self->m_field68;
}
