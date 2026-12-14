// Function: je_render_005dbe90
// Address:  0x005dbe90 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:42:28.553Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dbe90
/*
 * Notes:
 * Role & Subsystem:
 * `CAuroraRenderLight::SetPositionAndRadius` (VA 0x005dbe90, 35 bytes) in `Aurora_Renderer_D3D9.cpp`. Stores a 3D vector (`Vector3`, 12 bytes) and an immediately following 32-bit scalar parameter (4 bytes) into consecutive fields of a renderer light/camera/spatial node object. Called across UI, game logic, and CRT initialization routines (`0x005143e0`, `0x00526ec0`, `0x00527030`, `0x00527530`, `0x005289b0`, `0x0058ce80`).
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, `CAuroraRenderLight*`): Target renderer object.
 * - `vPos` (`[esp+0x4]`, `const Vector3&`): Reference to a 12-byte 3D position/direction vector copied to `this + 0x1c..0x27`.
 * - `fRadius` (`[esp+0x8]`, `float`): 32-bit float scalar stored directly into `this + 0x28` as raw 32-bit bits via GPR copy (no x87 FPU load/store).
 * 
 * Algorithm & Side Effects:
 * - Copies the three 32-bit components of `vPos` (`x`, `y`, `z`) into `m_vPosition` at offset `+0x1c` via a 3-word struct assignment, then writes `fRadius` to `m_fRadius` at offset `+0x28`.
 * - Pure setter with no branching, validation, or external calls; returns via `ret 0x8`.
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope` (`__thiscall`, callee cleans 8 bytes).
 * - Using a 12-byte `Vector3` struct assignment (`m_vPosition = vPos`) triggers MSVC 7.1's unrolled 3-dword copy using `lea eax, [ecx+0x1c]` and `esi` as the temporary register, followed by a plain integer `mov` of `[esp+0xc]` into `[ecx+0x28]`.
 */

#include "je_common.h"

class CAuroraRenderLight {
public:
    uint8_t m_pad00[0x1c];
    Vector3 m_vPosition;
    float m_fRadius;

    void SetPositionAndRadius(const Vector3& vPos, float fRadius);
};

void CAuroraRenderLight::SetPositionAndRadius(const Vector3& vPos, float fRadius) {
    m_vPosition = vPos;
    m_fRadius = fRadius;
}
