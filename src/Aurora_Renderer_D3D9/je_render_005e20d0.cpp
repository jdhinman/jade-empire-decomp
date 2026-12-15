// Function: je_render_005e20d0
// Address:  0x005e20d0 (66 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:04:50.724Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e20d0
/*
 * Notes:
 * Role & Subsystem:
 * `CAuroraBoundsNode::GetCenter` (`Aurora_Renderer_D3D9.cpp`) computes the 3D geometric midpoint of a renderer node's axis-aligned bounding box as `(m_vBoundsMin + m_vBoundsMax) / 2.0f` and returns the resulting `Vec3` by value.
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `__thiscall`): pointer to `CAuroraBoundsNode`:
 *   - `+0x44`: `m_vBoundsMin` (`Vec3`: `float x, y, z`), minimum corner of the bounding box.
 *   - `+0x6C`: `m_vBoundsMax` (`Vec3`: `float x, y, z`), maximum corner of the bounding box.
 * - Hidden sret pointer (`[esp+0x4]`, `Vec3*`, callee-cleaned `ret 0x4`, returned in `EAX`): caller-allocated destination for the returned `Vec3`.
 * 
 * Algorithm & Side Effects:
 * Computes the component-wise sum `m_vBoundsMin + m_vBoundsMax` into a 12-byte local `Vec3` temporary on the stack, then invokes the out-of-line `Vec3 operator/(const Vec3&, float)` with `2.0f` (`0x40000000`), passing the caller's sret pointer directly as the destination. Returns the sret pointer in `EAX` with no mutations to `this`.
 * 
 * Edge Cases & Codegen Notes:
 * Defining `Vec3` with explicit constructors (`Vec3()` and `Vec3(float, float, float)`) makes it a non-POD type in MSVC 7.1, enabling Return Value Optimization (RVO) so `operator/` writes directly into the caller's hidden return slot (`ESI`) and only a single 12-byte (`sub esp, 0xc`) temporary is allocated for `operator+`, matching all 22 instructions verbatim.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

inline Vec3 operator+(const Vec3& a, const Vec3& b) {
    return Vec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

Vec3 operator/(const Vec3& v, float fScalar);

struct CAuroraBoundsNode {
    uint8_t m_pad00[0x44];
    Vec3 m_vBoundsMin;
    uint8_t m_pad50[0x1C];
    Vec3 m_vBoundsMax;

    Vec3 GetCenter();
};

Vec3 CAuroraBoundsNode::GetCenter() {
    return (m_vBoundsMin + m_vBoundsMax) / 2.0f;
}
