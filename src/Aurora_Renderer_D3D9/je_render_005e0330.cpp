// Function: je_render_005e0330
// Address:  0x005e0330 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:14:11.265Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e0330
/*
 * Notes:
 * By-value 3D vector getter for an Aurora D3D9 renderer scene object (`CAuroraRenderObject::GetWorldPosition` in `Aurora_Renderer_D3D9.cpp`).
 * 
 * Calling convention and parameters:
 * - Uses x86 __thiscall with hidden struct-return (sret) pointer: `this` is passed in ECX, and the caller-allocated 12-byte `CVector3` destination pointer is passed on the stack at `[esp+0x4]`, cleaned up by callee (`ret 0x4`).
 * - Returns the sret destination pointer in EAX per the MSVC x86 C++ ABI for aggregates larger than 8 bytes.
 * 
 * Algorithm and side effects:
 * 1. Loads the caller-provided 12-byte return buffer pointer from `[esp+0x4]` into EAX and mirrors it into EDX.
 * 2. Advances ECX by +0x7c to address the embedded `CVector3` field (`m_vWorldPosition` at offsets +0x7c, +0x80, and +0x84).
 * 3. Saves ESI on the stack and performs a 3-dword copy (`x`, `y`, `z`) from `[ecx]`, `[ecx+4]`, and `[ecx+8]` into `[edx]`, `[edx+4]`, and `[edx+8]`, using ESI for the first two components and ECX for the third.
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

class CAuroraRenderObject {
public:
    unsigned char m_pad00[0x7c];
    CVector3 m_vWorldPosition;

    CVector3 GetWorldPosition() const;
};

CVector3 CAuroraRenderObject::GetWorldPosition() const {
    return m_vWorldPosition;
}
