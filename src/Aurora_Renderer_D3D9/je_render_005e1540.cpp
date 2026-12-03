// Function: je_render_005e1540
// Address:  0x005e1540 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:55:52.504Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e1540
/*
 * Notes:
 * Aurora D3D9 renderer subobject/member address accessor (sub_005e1540, VA 0x005e1540, 4 bytes) in Aurora_Renderer_D3D9.cpp. Uses 32-bit x86 __thiscall/__fastcall convention with the object pointer in ECX and zero stack arguments. Computes the address of the embedded member at offset +0x50 into EAX via `lea eax, [ecx+0x50]` and returns immediately with `ret`. Under MSVC .NET 2003 (cl.exe 13.10.3077, /O2 /Oy), returning the address of a struct member at offset 0x50 (`&self->field50`) emits a single `lea` instruction with frame pointer omission. Typically serves as a getter returning a pointer or reference to an embedded render-state subobject or transform block at +0x50.
 */

#include "je_common.h"

struct AuroraRenderState {
    uint8_t pad00[0x50];
    uint32_t field50;
};

uint32_t* __fastcall sub_005e1540(AuroraRenderState* self) {
    return &self->field50;
}
