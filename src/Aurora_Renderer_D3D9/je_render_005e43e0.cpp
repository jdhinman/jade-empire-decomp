// Function: je_render_005e43e0
// Address:  0x005e43e0 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:43:24.827Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e43e0
/*
 * Notes:
 * Role & Subsystem:
 * Signed-distance query (`CAuroraBoundingVolume::ComputeSignedDistance`) in `Aurora_Renderer_D3D9.cpp` that computes the Euclidean distance from an input 3D point to a bounding volume (centered/parameterized at `this + 0x6C` and `this + 0x9C`) and subtracts a query radius to yield a signed clearance value.
 * 
 * Parameters & Layout:
 * - `this` (`ECX`, `__thiscall`, callee cleans 8 bytes via `ret 0x8`): pointer to `CAuroraBoundingVolume`.
 * - `pPoint` (`[esp+0x4]`, `const Vector3*`): pointer to the query point in world or local space.
 * - `fRadius` (`[esp+0x8]`, `float`): sphere/probe radius subtracted from the Euclidean distance.
 * - `this + 0x6C`: `m_vCenter` (`Vector3` / geometry anchor block) passed as the second argument to the squared-distance helper.
 * - `this + 0x9C`: `m_vExtents` (`Vector3` / half-extents or axis parameters) passed as the third argument to the squared-distance helper.
 * - Return (`ST(0)`, `float`): signed distance `sqrt(distSq) - fRadius` (negative when intersecting within `fRadius`).
 * 
 * Algorithm & Side Effects:
 * Invokes the `__cdecl` squared-distance routine `ComputeBoxDistanceSquared(pPoint, &m_vCenter, &m_vExtents, NULL)` (`0x005D6740`), passing `NULL` for the optional closest-point output parameter. Takes the square root of the returned `ST(0)` value via inline `fsqrt`, subtracts `fRadius`, and returns the result on the x87 FPU stack. Pure read-only geometry query with no side effects.
 * 
 * Edge Cases & Invariants:
 * Assumes `ComputeBoxDistanceSquared` returns a non-negative squared distance so `fsqrt` never receives a negative domain value. When the query point lies inside the bounding volume (`distSq == 0.0f`), returns `-fRadius`.
 * 
 * Compiler Codegen Details:
 * Under MSVC .NET 2003 (`/O2 /Ob2 /Oi /Oy`), `sqrt(...)` is lowered to an inline `fsqrt` instruction immediately after the `__cdecl` call (before `add esp, 0x10` cleans the 4 pushed arguments), followed by `fsub DWORD PTR [esp+0x8]` directly against the stack parameter and `ret 0x8` with zero callee-saved registers or local frame.
 */

#include "je_common.h"
#include <math.h>

extern float ComputeBoxDistanceSquared(const Vector3* pPoint, const Vector3* pBoxCenter, const Vector3* pBoxAxes, Vector3* pClosestOut);

class CAuroraBoundingVolume {
public:
    unsigned char m_aHeader[0x6C];
    Vector3 m_vCenter;
    unsigned char m_aMidPad[0x24];
    Vector3 m_vExtents;

    float ComputeSignedDistance(const Vector3* pPoint, float fRadius);
};

float CAuroraBoundingVolume::ComputeSignedDistance(const Vector3* pPoint, float fRadius) {
    return (float)sqrt(ComputeBoxDistanceSquared(pPoint, &m_vCenter, &m_vExtents, 0)) - fRadius;
}
