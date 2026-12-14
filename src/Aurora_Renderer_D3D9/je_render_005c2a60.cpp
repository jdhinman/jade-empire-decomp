// Function: je_render_005c2a60
// Address:  0x005c2a60 (47 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:50:25.277Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c2a60
/*
 * Notes:
 * Role & Subsystem:
 * Four-component vector/plane helper in Aurora_Renderer_D3D9.cpp (VA 0x005C2A60, 47 bytes; called from renderer and shader setup paths including VA 0x005CE030, 0x005D2B70, 0x005E6FE0, 0x005E7400, 0x005F57C0, and 0x005F7330). Packs a `Vector3` and a scalar `w` component into a shared static `Vector4` scratch buffer and returns a reference to it.
 * 
 * Parameters & State:
 * Uses the `__cdecl` calling convention with two reference parameters: `const Vector3& vXYZ` (`[esp+0x4]`) and `const float& fW` (`[esp+0x8]`). Returns `Vector4&` in `EAX` pointing to the static 16-byte scratch global `g_vScratchVec4` at VA `0x0076F374` (`x` at `0x76F374`, `y` at `0x76F378`, `z` at `0x76F37C`, `w` at `0x76F380`).
 * 
 * Algorithm & Side Effects:
 * Copies `vXYZ.x`, `vXYZ.y`, `vXYZ.z`, and `fW` directly as 32-bit values into `g_vScratchVec4` and returns `&g_vScratchVec4`.
 * 
 * Edge Cases & Invariants:
 * Not re-entrant or thread-safe: every call overwrites the single static buffer at `0x0076F374`, so callers must consume or copy the returned `Vector4` before invoking `MakeVector4` again.
 * 
 * Compiler Codegen:
 * MSVC .NET 2003 (`/O2 /Oy`) copies all four floats using integer GPRs (`EAX`, `ECX`, `EDX`) without touching the x87 FPU stack, interleaves the load of `fW`'s address before storing `y`, and returns `mov eax, 0x76F374` framelessly (`stack_delta = 0`).
 */

#include "je_common.h"

static Vector4 g_vScratchVec4;

Vector4& __cdecl MakeVector4(const Vector3& vXYZ, const float& fW)
{
    g_vScratchVec4.x = vXYZ.x;
    g_vScratchVec4.y = vXYZ.y;
    g_vScratchVec4.z = vXYZ.z;
    g_vScratchVec4.w = fW;
    return g_vScratchVec4;
}
