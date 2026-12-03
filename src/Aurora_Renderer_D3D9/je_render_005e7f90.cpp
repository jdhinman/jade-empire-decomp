// Function: je_render_005e7f90
// Address:  0x005e7f90 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:56:04.914Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e7f90
/*
 * Notes:
 * Aurora D3D9 renderer boolean/byte flag accessor at VA 0x005e7f90 (Aurora_Renderer_D3D9.cpp, 4 bytes). Purpose: Reads and returns the 1-byte boolean flag (or uint8_t state byte) stored at offset 0x08 of the AuroraRenderFlagState object. Calling convention: Originally a C++ __thiscall member function taking no stack arguments (this pointer in ECX, 8-bit boolean return value in AL, plain ret). Modeled here as __fastcall taking const AuroraRenderFlagState* in ECX, which is ABI-identical to a 0-argument __thiscall method on 32-bit x86 MSVC. Struct layout: offset 0x00..0x07 opaque padding (pad00[0x08]), offset 0x08 bool m_bFlag08. MSVC .NET 2003 (cl.exe 13.10.3077 /O2 /Ob2 /Oi /Oy /EHsc- /GR-) compiles this directly into mov al, BYTE PTR [ecx+0x8]; ret without zero-extending to EAX.
 */

#include "je_common.h"

struct AuroraRenderFlagState {
    uint8_t pad00[0x08];
    bool m_bFlag08;
};

bool __fastcall sub_005e7f90(const AuroraRenderFlagState* self) {
    return self->m_bFlag08;
}
