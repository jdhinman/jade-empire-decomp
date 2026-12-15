// Function: je_render_005ef1b0
// Address:  0x005ef1b0 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:16:33.559Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ef1b0
/*
 * Notes:
 * By-value 3D vector setter (`CAuroraSceneRenderer::SetCameraPosition`) in the Direct3D 9 Aurora scene renderer subsystem (`Aurora_Renderer_D3D9.cpp`, located near debug render flags `EnableEmitters`, `EnableShadows`, and `EnableCrustEffects`). Updates a 12-byte `Vector3` member embedded at offset `+0x478` inside the renderer state structure.
 * 
 * Parameters and Layout:
 * - `this` (`ECX`, `__thiscall`): Pointer to the `CAuroraSceneRenderer` instance (at least `0x484` bytes).
 * - `vPos` (`[esp+0x4]..[esp+0xc]`, 12 bytes by value, callee-cleaned via `ret 0xc`): Incoming `Vector3` (`float x, y, z`).
 * - `+0x478` (`m_vCameraPosition`, `Vector3`): Target 3-float vector field stored directly in the renderer object.
 * 
 * Algorithm and Side Effects:
 * - Loads `vPos.x` and `vPos.y` into `EAX` and `EDX`, adjusts `ECX` by `+0x478` to point directly at `m_vCameraPosition`, stores `x`, loads `vPos.z` into `EAX`, stores `y` and `z`, and cleans 12 bytes of stack arguments (`ret 0xc`).
 * - Pure member assignment with no validation, clamping, or external side effects.
 * 
 * Compiler Codegen Notes:
 * - Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), assigning a 12-byte POD `Vector3` passed by value into a member at a large displacement (`+0x478`) triggers aggregate copy codegen that emits `add ecx, 0x478` followed by three 32-bit `mov` stores, matching all 8 instructions (29 bytes) with zero stack delta.
 */

#include "je_common.h"

struct CAuroraSceneRenderer {
    uint8_t m_pad0[0x478];
    Vector3 m_vCameraPosition;

    void SetCameraPosition(Vector3 vPos);
};

void CAuroraSceneRenderer::SetCameraPosition(Vector3 vPos) {
    m_vCameraPosition = vPos;
}
