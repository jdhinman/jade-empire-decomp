// Function: je_render_005db380
// Address:  0x005db380 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:55:20.264Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005db380
/*
 * Notes:
 * Simple 32-bit member accessor in Aurora_Renderer_D3D9.cpp at VA 0x005db380 (4 bytes). Loads a 32-bit integer or pointer field at offset +0x0C from the D3D9 renderer object passed in ECX and returns it in EAX. In BioWare Aurora/Odyssey C++ classes compiled with MSVC .NET 2003 (cl 13.10.3077), zero-argument __thiscall methods receive the implicit this pointer in ECX and exit with a plain ret, matching the ABI of a single-argument __fastcall function. With /O2 /Ob2 /Oi /Oy /EHsc- /GR-, VC7.1 omits frame pointer setup and emits a single mov eax, DWORD PTR [ecx+0xc] instruction followed by ret, which is typical for lightweight virtual or non-virtual property getters in the renderer hierarchy.
 */

#include "je_common.h"

struct RenderObject {
    uint8_t pad00[0x0c];
    uint32_t m_field0c;
};

uint32_t __fastcall sub_005db380(const RenderObject* self) {
    return self->m_field0c;
}
