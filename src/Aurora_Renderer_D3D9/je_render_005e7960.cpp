// Function: je_render_005e7960
// Address:  0x005e7960 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:35:04.871Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e7960
/*
 * Notes:
 * Subsystem & Role:
 * Virtual 3D vector transformation wrapper (`CAurRenderDx::TransformWorldPoint`, vtable entry `0x0070b63c`, adjacent to `Dx9_State.h`, `.lyt`, `roomcount`, and `trackcount`) in `Aurora_Renderer_D3D9.cpp` that forwards a by-value `Vector3` and integer parameter to `m_pViewport->TransformPoint` (`0x005f3c70`).
 * 
 * Parameters & Struct Offsets:
 * Uses standard MSVC `__thiscall` hidden-return-slot convention (`this` in `ECX`, `ret 0x14` = 4-byte hidden `Vector3*` return slot + 12-byte `Vector3 vPoint` + 4-byte `int nMode`):
 * - `this + 0x444` (`m_pViewport`): pointer to `CAurRenderViewport`.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `nMode` (`[esp+0x14]`) into `EAX` and `m_pViewport` (`[ecx+0x444]`) into `ECX`.
 * 2. Saves `ESI` and loads the hidden `Vector3*` return slot into `ESI`.
 * 3. Pushes `nMode`, `&vPoint` (`lea edx, [esp+0x10]; push edx`), and the hidden return slot `ESI`, then invokes `CAurRenderViewport::TransformPoint` (`0x005f3c70`).
 * 4. Returns `ESI` in `EAX`, restores `ESI`, and pops `0x14` bytes of stack arguments.
 * 
 * Compiler Codegen Notes:
 * Taking `Vector3 vPoint` by value and forwarding it by const-reference to a callee returning `Vector3` by value causes MSVC 7.1 `/O2 /Oy` to reuse the caller's hidden return slot directly, reproducing all 12 instructions (33 bytes) with zero stack delta.
 */

struct Vector3 {
    float x;
    float y;
    float z;
};

class CAurRenderViewport {
public:
    Vector3 TransformPoint(const Vector3& rPoint, int nMode);
};

class CAurRenderDx {
public:
    unsigned char m_pad00[0x444];
    CAurRenderViewport* m_pViewport;

    Vector3 TransformWorldPoint(Vector3 vPoint, int nMode);
};

Vector3 CAurRenderDx::TransformWorldPoint(Vector3 vPoint, int nMode) {
    return m_pViewport->TransformPoint(vPoint, nMode);
}
