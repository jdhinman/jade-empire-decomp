// Function: je_render_005e2490
// Address:  0x005e2490 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:31:14.070Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e2490
/*
 * Notes:
 * Function role and subsystem:
 * Member method `CAuroraCapsuleVolume::SignedDistanceToPoint` in the Aurora D3D9 renderer spatial-geometry subsystem. It computes the signed distance from a 3D query point to a capsule/bounding volume defined by two endpoint vectors stored on the object and a radius parameter.
 * 
 * Parameters and key struct offsets:
 * Uses `__thiscall` with `this` (`CAuroraCapsuleVolume*`) in `ecx` and two stack parameters:
 * - `pPoint` (`[esp+0x4]`): `const Vector3*` query point.
 * - `fRadius` (`[esp+0x8]`): `float` radius subtracted from the segment distance (callee-cleaned via `ret 0x8`).
 * - `this + 0x44`: `Vector3 m_vStart` (first segment endpoint).
 * - `this + 0x6C`: `Vector3 m_vEnd` (second segment endpoint).
 * 
 * Algorithm and side effects:
 * 1. Pushes `0` (null `pOutParam`), `&m_vEnd` (`ecx + 0x6C`), `&m_vStart` (`ecx + 0x44`), and `pPoint`.
 * 2. Calls `PointToSegmentDistSq` (at VA 0x005D5260), which returns the squared Euclidean distance on `st(0)`.
 * 3. Computes the square root inline via `fsqrt` (MSVC `/Oi` intrinsic `sqrt`), cleans up 16 bytes of `__cdecl` arguments (`add esp, 0x10`), and subtracts `fRadius` (`fsub DWORD PTR [esp+0x8]`), returning the signed distance on `st(0)`.
 * 
 * Edge cases and compiler codegen:
 * Negative return values indicate the point lies inside the capsule radius. Under MSVC 7.1 `/O2 /Oi /Oy`, `sqrt(...)` lowers directly to `fsqrt` interleaved before `add esp, 0x10` for FPU latency hiding.
 */

#include <math.h>

struct Vector3 {
    float x;
    float y;
    float z;
};

extern float PointToSegmentDistSq(const Vector3* pPoint, const Vector3* pSegStart, const Vector3* pSegEnd, float* pOutParam);

class CAuroraCapsuleVolume {
public:
    unsigned char m_pad00[0x44];
    Vector3 m_vStart;
    unsigned char m_pad50[0x1C];
    Vector3 m_vEnd;

    float SignedDistanceToPoint(const Vector3* pPoint, float fRadius);
};

float CAuroraCapsuleVolume::SignedDistanceToPoint(const Vector3* pPoint, float fRadius) {
    return (float)sqrt(PointToSegmentDistSq(pPoint, &m_vStart, &m_vEnd, 0)) - fRadius;
}
