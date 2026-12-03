// Function: je_render_0062fad0
// Address:  0x0062fad0 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:32:34.466Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062fad0
/*
 * Notes:
 * Purpose: Sets bit 0x20 (bit 5) in a 32-bit state/dirty bitfield of the D3D9 Aurora renderer object (Aurora_Renderer_D3D9.cpp), flagging a subsystem or cached render state without clearing other bits. Struct layout: ECX holds the CAuroraRendererD3D9 this pointer; offset 0x1e4 (484 bytes) is a uint32_t bitfield (m_nDirtyFlags). ABI and codegen rationale: A non-static member function with zero parameters uses MSVC __thiscall (this in ECX, plain ret). Under /O2 /Oy, bitwise OR with 0x20u folds into a single read-modify-write instruction (or dword ptr [ecx+0x1e4], 0x20) using the compact sign-extended 8-bit immediate encoding, plus ret, requiring no stack frame. Edge cases: The operation is idempotent if bit 0x20 is already set, assumes a non-null this pointer, and performs no locking.
 */

#include "je_common.h"

class CAuroraRendererD3D9 {
public:
    uint8_t pad_000[0x1e4];
    uint32_t m_nDirtyFlags;

    void sub_0062fad0();
};

void CAuroraRendererD3D9::sub_0062fad0() {
    m_nDirtyFlags |= 0x20u;
}
