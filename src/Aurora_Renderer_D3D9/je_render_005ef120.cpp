// Function: je_render_005ef120
// Address:  0x005ef120 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:35:00.839Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ef120
/*
 * Notes:
 * Subsystem & Role:
 * Virtual 3D camera position getter (`CAurRenderScene::GetCameraPosition`, vtable entry `0x0070b51c`, adjacent to `c_FocusGob`, `GG_RimLightMap`, `EnableEmitters`, and `EnableShadows`) in `Aurora_Renderer_D3D9.cpp` that returns a copy of the 12-byte `Vector3` at offset `+0x434` by value.
 * 
 * Parameters & Struct Offsets:
 * Uses standard MSVC `__thiscall` hidden-return-slot convention (`this` in `ECX`, pointer to caller-allocated 12-byte `Vector3` return buffer at `[esp+0x4]`, callee-cleaned via `ret 0x4`, returning the buffer pointer in `EAX`):
 * - `this + 0x434..+0x43f` (`m_vCameraPos`): 12-byte `Vector3` (`x`, `y`, `z`).
 * 
 * Algorithm & Side Effects:
 * 1. Loads the hidden return buffer pointer into `EAX` (and `EDX`) and advances `ECX` by `0x434`.
 * 2. Saves `ESI` and copies the three 32-bit components (`+0x0`, `+0x4`, `+0x8`) from `[ecx]` into `[edx]`.
 * 3. Restores `ESI`, returns the destination buffer pointer in `EAX`, and pops the 4-byte hidden pointer (`ret 0x4`).
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, returning a 12-byte POD `Vector3` member by value emits this exact 12-instruction, 33-byte function with zero stack delta.
 */

struct Vector3 {
    float x;
    float y;
    float z;
};

class CAurRenderScene {
public:
    unsigned char m_pad00[0x434];
    Vector3 m_vCameraPos;

    Vector3 GetCameraPosition();
};

Vector3 CAurRenderScene::GetCameraPosition() {
    return m_vCameraPos;
}
