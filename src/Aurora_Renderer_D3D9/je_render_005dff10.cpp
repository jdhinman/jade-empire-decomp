// Function: je_render_005dff10
// Address:  0x005dff10 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:40:51.532Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dff10
/*
 * Notes:
 * Role & Subsystem:
 * 3D vector property setter (`CAuroraNodeTransform::SetPosition`) in the Aurora renderer (`Aurora_Renderer_D3D9.cpp`). Updates a 12-byte `Vector3` member at offset `+0x7C` on the target render/scene node object and returns the assigned vector by value.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): `CAuroraNodeTransform` instance; offset `+0x7C` (`Vector3 m_vPosition`, 12 bytes: `x` at `+0x7C`, `y` at `+0x80`, `z` at `+0x84`).
 * - Hidden return-value buffer (`Vector3*`, `[esp+4]` at entry): caller-allocated 12-byte slot required by MSVC x86 ABI for structs larger than 8 bytes returned by value; returned in `eax`.
 * - vPos (`Vector3`, `[esp+8..+0x10]` at entry): 12-byte 3D vector passed by value on the stack.
 * 
 * Algorithm & Side Effects:
 * Copies the three 32-bit components (`x`, `y`, `z`) of `vPos` into `this->m_vPosition` at `+0x7C..+0x84`, then copies the same three components into the caller's hidden return buffer and returns that buffer pointer in `eax`, cleaning 16 bytes of stack arguments (`ret 0x10`).
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) transfers all three floats as raw 32-bit integer register moves (`ecx`, `edx`, `esi`) without touching the x87 FPU, reuses the three loaded register values for both the member store and the RVO return buffer store (`edi`), and keeps `eax` pointing to the return slot.
 */

#include "je_common.h"

class CAuroraNodeTransform {
public:
    unsigned char m_pad00[0x7C];
    Vector3 m_vPosition;

    Vector3 SetPosition(Vector3 vPos);
};

Vector3 CAuroraNodeTransform::SetPosition(Vector3 vPos) {
    m_vPosition = vPos;
    return m_vPosition;
}
