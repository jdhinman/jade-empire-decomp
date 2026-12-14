// Function: je_render_005b4ad0
// Address:  0x005b4ad0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:12:30.600Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b4ad0
/*
 * Notes:
 * By-value 3D vector getter for an Aurora renderer scene/node transform object (`CAuroraNodeTransform::GetPosition` in `Aurora_Renderer_D3D9.cpp`).
 * 
 * Calling convention and parameters:
 * - Uses x86 __thiscall with hidden struct-return (sret) pointer: `this` is passed in ECX, and the caller-allocated 12-byte `CVector3` destination pointer is passed on the stack at `[esp+0x4]`, cleaned up by the callee (`ret 0x4`).
 * - Returns the sret destination pointer in EAX per the MSVC x86 C++ ABI for aggregates larger than 8 bytes.
 * 
 * Algorithm and side effects:
 * 1. Loads the caller-provided 12-byte return buffer pointer from `[esp+0x4]` into EAX and aliases it into EDX.
 * 2. Advances ECX by +0x78 to point directly at the embedded `CVector3` member (`m_vPosition` at offsets +0x78, +0x7c, and +0x80).
 * 3. Saves ESI on the stack and performs a 3-dword copy (`x`, `y`, `z`) from `[ecx]`, `[ecx+4]`, and `[ecx+8]` into `[edx]`, `[edx+4]`, and `[edx+8]`, using ESI as the temporary for the first two components and ECX for the third.
 * 4. Restores ESI and returns `ret 0x4` with EAX holding the sret pointer.
 * 
 * Edge cases and codegen notes:
 * - Pure read-only accessor with no null check on `this` or the sret buffer; callers must provide a valid object instance and stack/destination `CVector3` storage.
 * - Exact 30-byte MSVC 7.1 `/O2` aggregate-return copy codegen (12 instructions, `stack_delta=0`).
 */

struct CVector3 {
    float x;
    float y;
    float z;
};

class CAuroraNodeTransform {
public:
    unsigned char m_pad00[0x78];
    CVector3 m_vPosition;

    CVector3 GetPosition() const;
};

CVector3 CAuroraNodeTransform::GetPosition() const {
    return m_vPosition;
}
