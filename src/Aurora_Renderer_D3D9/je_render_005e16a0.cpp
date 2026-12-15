// Function: je_render_005e16a0
// Address:  0x005e16a0 (145 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:33:02.410Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e16a0
/*
 * Notes:
 * CCameraMath::ComputeOffsetPoint (VA 0x005e16a0, 145 bytes, Aurora_Renderer_D3D9.cpp) computes a 3D point displaced from vFrom along the unit direction toward vTo by fDistance: `vFrom + NormalizeVector(vTo - vFrom) * fDistance`.
 * 
 * Calling convention and parameters (0x10 bytes callee-cleaned):
 * - Hidden return pointer (`CVector3*`, +0x04): receives the resulting 3D point by value and is returned in EAX.
 * - vFrom (+0x08, const CVector3&): origin position vector.
 * - vTo (+0x0C, const CVector3&): target position vector defining the direction ray.
 * - fDistance (+0x10, float): scalar distance to advance along the normalized direction.
 * 
 * Callee and algorithm:
 * 1. Subtracts `vTo - vFrom` via inline `CVector3::operator-` and assigns the temporary into local `CVector3 vDir`.
 * 2. Calls `__cdecl CVector3 NormalizeVector(const CVector3&)` (VA 0x005c0b50), which computes `v / sqrt(x*x + y*y + z*z)` with a zero-length guard and writes the unit vector into a stack temporary.
 * 3. Multiplies the unit vector by `fDistance` via inline `CVector3::operator*`, adds `vFrom` via inline `CVector3::operator+`, and writes the final `(x, y, z)` directly into the caller's hidden return buffer.
 * 
 * Compiler codegen notes:
 * Default-constructing `CVector3 vDir;` and assigning `vDir = vTo - vFrom;` prevents copy elision into `vDir`, causing MSVC 7.1 (/O2) to allocate a 0x24-byte (3-vector) stack frame, copy the `operator-` temporary into `vDir` before calling `NormalizeVector`, and reuse the dead `[esp+0x04..0x0b]` temporary slot for the scaled vector (45/45 instructions exact, stack_delta=0).
 */

#include "je_common.h"

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    inline CVector3 operator-(const CVector3& rhs) const {
        return CVector3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    inline CVector3 operator+(const CVector3& rhs) const {
        return CVector3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    inline CVector3 operator*(float fScale) const {
        return CVector3(x * fScale, y * fScale, z * fScale);
    }
};

extern CVector3 __cdecl NormalizeVector(const CVector3& v);

class CCameraMath {
public:
    CVector3 ComputeOffsetPoint(const CVector3& vFrom, const CVector3& vTo, float fDistance);
};

CVector3 CCameraMath::ComputeOffsetPoint(const CVector3& vFrom, const CVector3& vTo, float fDistance) {
    CVector3 vDir;
    vDir = vTo - vFrom;
    return vFrom + NormalizeVector(vDir) * fDistance;
}
