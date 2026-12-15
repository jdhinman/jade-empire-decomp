// Function: je_render_00599240
// Address:  0x00599240 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:17:18.580Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00599240
/*
 * Notes:
 * By-value 3D vector getter (`CLtiDx9State::GetLightDirection`) in the Lti Direct3D 9 render state subsystem (`..\commoninclude\Lti\Dx9_State.h` / `Aurora_Renderer_D3D9.cpp`). Returns a copy of the 12-byte `Vector3` field stored at offset `+0x40` inside the D3D9 state object.
 * 
 * Parameters and Layout:
 * - `this` (`ECX`, `__thiscall`): Const pointer to the `CLtiDx9State` instance (at least `0x4C` bytes).
 * - Hidden sret pointer (`[esp+0x4]`, callee-cleaned via `ret 0x4`): Caller-allocated 12-byte destination buffer for the returned `Vector3`.
 * - `+0x40` (`m_vLightDirection`, `Vector3`): Source 3-float vector (`x, y, z`).
 * 
 * Algorithm and Side Effects:
 * - Loads the hidden return buffer pointer into `EAX` (preserving it as the ABI return value) and `EDX`, advances `ECX` by `+0x40` to point to `m_vLightDirection`, saves `ESI`, copies all three 32-bit components (`+0x00`, `+0x04`, `+0x08`) into `[edx+0x00..+0x08]`, restores `ESI`, and returns `EAX` via `ret 0x4`.
 * - Pure const getter with no side effects on the state object.
 * 
 * Compiler Codegen Notes:
 * - Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), returning a 12-byte POD `Vector3` by value uses the hidden-pointer sret convention and expands the member copy into `add ecx, 0x40`, `push esi`, three 32-bit loads/stores, and `pop esi; ret 4`, matching all 12 instructions (30 bytes) exactly.
 */

#include "je_common.h"

struct CLtiDx9State {
    uint8_t m_pad0[0x40];
    Vector3 m_vLightDirection;

    Vector3 GetLightDirection() const;
};

Vector3 CLtiDx9State::GetLightDirection() const {
    return m_vLightDirection;
}
