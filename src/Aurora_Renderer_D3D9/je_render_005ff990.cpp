// Function: je_render_005ff990
// Address:  0x005ff990 (5 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:09:00.836Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ff990
/*
 * Notes:
 * Simple boolean flag setter in Aurora_Renderer_D3D9.cpp (VA 0x005ff990, 5 bytes). Uses MSVC .NET 2003 (cl.exe 13.10.3077) __thiscall calling convention with the object instance pointer passed in ECX and zero stack parameters. Writes constant 1 (true) to the 1-byte boolean member at offset +0x4 via `mov BYTE PTR [ecx+0x4], 0x1` and returns immediately. Offset +0x00 is typically a 4-byte vtable pointer or header word, making +0x04 the first state flag (such as a dirty, enabled, or active flag) on this Aurora D3D9 renderer object. Modders inspecting or hooking this setter can track when the renderer marks this resource dirty or active.
 */

#include "je_common.h"

class AuroraRenderState {
public:
    uint8_t m_pad00[0x4];
    bool m_isDirty;

    void sub_005ff990();
};

void AuroraRenderState::sub_005ff990() {
    m_isDirty = true;
}
