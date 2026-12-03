// Function: je_render_005b4ac0
// Address:  0x005b4ac0 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:55:41.204Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b4ac0
/*
 * Notes:
 * Aurora D3D9 renderer subobject/member address accessor (sub_005b4ac0, VA 0x005b4ac0, 4 bytes) in Aurora_Renderer_D3D9.cpp. Uses 32-bit x86 __thiscall/__fastcall convention with the object pointer in ECX and zero stack arguments. Computes the address of the embedded member at offset +0x24 into EAX via `lea eax, [ecx+0x24]` and returns immediately with `ret`. Under MSVC .NET 2003 (cl.exe 13.10.3077, /O2 /Oy), returning the address of a struct field (`&self->field24`) produces a single `lea` instruction with no frame setup. Commonly used for returning a pointer or reference to an embedded sub-struct, vector, or render-state block at +0x24.
 */

#include "je_common.h"

struct AuroraRenderBlock {
    uint8_t pad00[0x24];
    uint32_t field24;
};

uint32_t* __fastcall sub_005b4ac0(AuroraRenderBlock* self) {
    return &self->field24;
}
