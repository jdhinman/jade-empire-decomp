// Function: je_render_005e1ba0
// Address:  0x005e1ba0 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:39:41.000Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e1ba0
/*
 * Notes:
 * Subsystem & Role:
 * `CAuroraSceneNode::ComputeSignedDistance` is a `__thiscall` spatial query helper in `Aurora_Renderer_D3D9.cpp` that computes the signed Euclidean distance from a 3D query point to a bounding sphere centered at the node's position.
 * 
 * Parameters & Data Structures:
 * - `this` (`ECX`): pointer to `CAuroraSceneNode`, storing a 3D world/local-space position `Vector3 m_vPosition` at offset `+0x44` (`x` at `+0x44`, `y` at `+0x48`, `z` at `+0x4C`).
 * - `pPoint` (`[esp+0x4]`): pointer to a `const Vector3` query coordinate.
 * - `fRadius` (`[esp+0x8]`): `float` radius subtracted from the center-to-point distance.
 * - `Vector3Length`: external `__cdecl` helper returning the Euclidean length of a `const Vector3*` on the x87 FPU stack (`ST(0)`).
 * 
 * Algorithm & Side Effects:
 * The method constructs a local stack `Vector3 vDelta = *pPoint - m_vPosition` component-by-component, passes `&vDelta` to `Vector3Length`, and subtracts `fRadius` from the returned magnitude on `ST(0)`. The function is read-only and has no side effects.
 * 
 * Edge Cases & Codegen:
 * A negative return value indicates `pPoint` lies inside the sphere of radius `fRadius` around `m_vPosition`, zero indicates on the surface, and positive indicates outside. Callers must ensure `pPoint` is non-null. Under MSVC 7.1 `/O2`, the 12-byte local `vDelta` is allocated via `sub esp, 0xC`, `lea eax, [esp]; push eax` is interleaved with the third `fsub`/`fstp [esp+0xC]`, and cleanup merges the local frame and `__cdecl` argument into `add esp, 0x10; ret 8`.
 */

#include "je_common.h"

extern "C" float Vector3Length(const Vector3* pVec);

class CAuroraSceneNode {
public:
    uint8_t m_aHeader[0x44];
    Vector3 m_vPosition;

    float ComputeSignedDistance(const Vector3* pPoint, float fRadius);
};

float CAuroraSceneNode::ComputeSignedDistance(const Vector3* pPoint, float fRadius) {
    Vector3 vDelta;
    vDelta.x = pPoint->x - m_vPosition.x;
    vDelta.y = pPoint->y - m_vPosition.y;
    vDelta.z = pPoint->z - m_vPosition.z;
    return Vector3Length(&vDelta) - fRadius;
}
