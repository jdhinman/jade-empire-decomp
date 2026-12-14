// Function: je_render_005e1740
// Address:  0x005e1740 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:14:24.056Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e1740
/*
 * Notes:
 * By-value 3D vector/RGB getter for an Aurora D3D9 renderer light/effect object (`CAuroraRenderLight::GetColor` in `Aurora_Renderer_D3D9.cpp`).
 * 
 * Calling convention and parameters:
 * - Uses x86 __thiscall with hidden struct-return (sret) pointer: `this` is passed in ECX, and the caller-allocated 12-byte `CVector3` destination pointer is passed on the stack at `[esp+0x4]`, cleaned up by callee (`ret 0x4`).
 * - Returns the sret destination pointer in EAX per the MSVC x86 C++ ABI for aggregates larger than 8 bytes.
 * 
 * Algorithm and side effects:
 * 1. Loads the caller-provided 12-byte return buffer pointer from `[esp+0x4]` into EAX and mirrors it into EDX.
 * 2. Advances ECX by +0x44 to address the embedded 12-byte vector field (`m_vColor` at offsets +0x44, +0x48, and +0x4c).
 * 3. Saves ESI on the stack and copies the 3 dwords (`x/r`, `y/g`, `z/b`) from `[ecx]`, `[ecx+4]`, and `[ecx+8]` into `[edx]`, `[edx+4]`, and `[edx+8]`, using ESI for the first two components and ECX for the third.
 * 4. Restores ESI and returns `ret 0x4` with EAX holding the sret pointer.
 * 
 * Edge cases and codegen notes:
 * - Pure read-only accessor with no null checks on `this` or the return buffer; callers must pass a valid object pointer and 12-byte destination storage.
 * - Exact 30-byte MSVC 7.1 `/O2` aggregate-return copy codegen (12 instructions, `stack_delta=0`).
 */

struct CVector3 {
    float x;
    float y;
    float z;
};

class CAuroraRenderLight {
public:
    unsigned char m_pad00[0x44];
    CVector3 m_vColor;

    CVector3 GetColor() const;
};

CVector3 CAuroraRenderLight::GetColor() const {
    return m_vColor;
}
