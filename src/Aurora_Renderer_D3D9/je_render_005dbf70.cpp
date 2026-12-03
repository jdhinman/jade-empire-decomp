// Function: je_render_005dbf70
// Address:  0x005dbf70 (5 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:08:50.519Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dbf70
/*
 * Notes:
 * Simple 16-bit field getter in Aurora_Renderer_D3D9.cpp (VA 0x005dbf70, 5 bytes). Uses 32-bit x86 __thiscall / __fastcall ABI with the object pointer passed in ECX and no stack parameters, returning the 16-bit unsigned value at struct offset +0x2C in AX and returning via plain `ret`. Commonly represents a packed renderer flag word, index, or resource type identifier in the Aurora D3D9 rendering subsystem. Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2 /Ob2 /Oi /Oy, returning a uint16_t member compiles directly to `mov ax, WORD PTR [ecx+0x2c]; ret` with the 0x66 operand-size prefix.
 */

#include "je_common.h"

struct CAuroraRenderObject {
    uint8_t pad00[0x2C];
    uint16_t m_nRenderFlags;
};

uint16_t __fastcall sub_005dbf70(const CAuroraRenderObject* pObj) {
    return pObj->m_nRenderFlags;
}
