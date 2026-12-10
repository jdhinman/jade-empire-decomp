// Function: je_crt_004303b0
// Address:  0x004303b0 (238 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:13:00.724Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004303b0
/*
 * Notes:
 * `ArePointsOnSameSide` (at `0x004303b0`, 238 bytes) is a 3D computational-geometry helper (`__stdcall`, `ret 0x10`) that tests whether two 3D points `pPoint1` and `pPoint2` lie on the same side of the directed line segment `(pLineA, pLineB)` — the standard building block for point-in-triangle tests in collision and walkmesh queries.
 * 
 * ### Parameters & Key Types
 * - `pPoint1` (`const CFloatVec3*`, `[esp+0x34]`): First query point `(x, y, z)`.
 * - `pPoint2` (`const CFloatVec3*`, `[esp+0x38]`): Second query point `(x, y, z)`.
 * - `pLineA` (`const CFloatVec3*`, `[esp+0x3c]`): Base endpoint `A` of the dividing edge.
 * - `pLineB` (`const CFloatVec3*`, `[esp+0x40]`): Opposite endpoint `B` of the dividing edge.
 * - `CFloatVec3`: 12-byte 3D vector `{ float x, y, z; }` with user-defined default constructor so MSVC 7.1 passes hidden sret buffers directly without redundant POD struct copies.
 * 
 * ### Algorithm & Side Effects
 * 1. Computes edge vector `*pLineB - *pLineA` and offset `*pPoint1 - *pLineA`, passing both by `const CFloatVec3&` into `__cdecl CrossProduct` (`0x005c0c00`) to obtain `vCross1` via hidden sret pointer.
 * 2. Repeats for `*pPoint2 - *pLineA` to obtain `vCross2 = CrossProduct(*pLineB - *pLineA, *pPoint2 - *pLineA)`.
 * 3. Evaluates the dot product `vCross1.x * vCross2.x + vCross1.y * vCross2.y + vCross1.z * vCross2.z` on the x87 stack and compares against `0.0f` (`0x006e1848`).
 * 4. Returns `1` if the dot product is `>= 0.0f` (`test ah, 0x1; jne return 0`), or `0` otherwise. Pure function with no side effects.
 * 
 * ### Compiler Codegen Notes
 * MSVC 7.1 `/O2` allocates a 48-byte (`0x30`) stack frame holding the two 12-byte sret cross-product vectors and two 12-byte subtraction temporaries (reused across the two calls), coalesces the two `__cdecl` `CrossProduct` argument cleanups into a single `add esp, 0x18` after the second call, and interleaves `pop edi`/`pop esi` into the x87 dot-product pipeline.
 */

#include "je_common.h"

struct CFloatVec3 {
    float x;
    float y;
    float z;

    CFloatVec3() {}
    CFloatVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

inline CFloatVec3 operator-(const CFloatVec3& a, const CFloatVec3& b) {
    return CFloatVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

extern CFloatVec3 __cdecl CrossProduct(const CFloatVec3& a, const CFloatVec3& b);

int32_t __stdcall ArePointsOnSameSide(const CFloatVec3* pPoint1, const CFloatVec3* pPoint2, const CFloatVec3* pLineA, const CFloatVec3* pLineB) {
    CFloatVec3 vCross1 = CrossProduct(*pLineB - *pLineA, *pPoint1 - *pLineA);
    CFloatVec3 vCross2 = CrossProduct(*pLineB - *pLineA, *pPoint2 - *pLineA);
    if (vCross1.x * vCross2.x + vCross1.y * vCross2.y + vCross1.z * vCross2.z >= 0.0f) {
        return 1;
    }
    return 0;
}
