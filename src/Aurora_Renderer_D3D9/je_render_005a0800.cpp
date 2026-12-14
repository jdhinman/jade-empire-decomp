// Function: je_render_005a0800
// Address:  0x005a0800 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:39:45.030Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a0800
/*
 * Notes:
 * Role & Subsystem:
 * Virtual setter method on an Aurora D3D9 renderer scene object (`CAuroraSceneObject::SetPosition`, `Aurora_Renderer_D3D9.cpp`), installed in two class vtables (slot offset 0x1ac in vtable 0x00706f68 and slot offset 0x9c in vtable 0x0070efe8), immediately preceding its companion 4-float orientation/quaternion setter at offset 0x84.
 * 
 * Parameters & Layout:
 * Uses the standard x86 `__thiscall` ABI (`this` in `ECX`) with a 12-byte `Vector3` passed by value and returned by value. Because `Vector3` exceeds 8 bytes, MSVC passes a hidden return-value destination pointer (`sret`) as the first stack argument (`[esp+4]`), followed by the three 32-bit float components of `vPos` (`x, y, z` at `[esp+8..0x10]`), cleaning 16 bytes on return (`ret 0x10`).
 * - `this + 0x78`: `Vector3 m_vPosition` (12 bytes: `x` at +0x78, `y` at +0x7c, `z` at +0x80), adjacent to the 16-byte orientation field at +0x84.
 * 
 * Algorithm & Side Effects:
 * Assigns `m_vPosition = vPos` by copying all three 32-bit components directly via integer registers (`ecx`, `edx`, `esi`) without x87 FPU loads, then writes the same three components into the caller-supplied `sret` buffer (`edi`) and returns the `sret` pointer in `EAX`. No dirty flags, child-transform invalidation, or null checks are performed; callers must ensure `this` and the hidden return buffer are valid.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 `/O2 /Oy`, aggregate copy of the 12-byte POD struct avoids `rep movsd`, emitting three register-cached dword stores to `this + 0x78` followed by three stores to the `sret` buffer with `esi`/`edi` preserved around the copy.
 */

#include "je_common.h"

class CAuroraSceneObject {
public:
    unsigned char m_pad00[0x78];
    Vector3 m_vPosition;

    Vector3 SetPosition(Vector3 vPos);
};

Vector3 CAuroraSceneObject::SetPosition(Vector3 vPos) {
    m_vPosition = vPos;
    return m_vPosition;
}
