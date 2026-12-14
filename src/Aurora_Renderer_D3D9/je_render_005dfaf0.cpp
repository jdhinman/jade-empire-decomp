// Function: je_render_005dfaf0
// Address:  0x005dfaf0 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:54:43.555Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dfaf0
/*
 * Notes:
 * Computes the negated local Z-axis (camera forward/view direction vector) from a w-first orientation quaternion stored at offset +0x88 in CRenderCamera::GetViewDirection.
 * 
 * Parameters & Struct Layout:
 * - this (const CRenderCamera* in ECX): QuatWXYZ m_qOrientation at offset +0x88 (w at +0x88, x at +0x8c, y at +0x90, z at +0x94).
 * - Return value (Vec3 by value, callee-clean ret 0x4 via hidden sret pointer): negated rotated +Z unit axis (-x, -y, -z).
 * 
 * Algorithm & Side Effects:
 * - Evaluates the third column of the quaternion rotation matrix:
 *   - fX = 2 * (y * w + x * z)
 *   - fY = 2 * (y * z - x * w)
 *   - fZ = 1 - 2 * (y * y + x * x)
 * - Constructs Vec3(fX, fY, fZ) and returns its component-wise negation via Vec3::operator-().
 * - Pure read-only calculation with no side effects.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 reserves 0xc bytes for vAxis, keeps fX and fY on the x87 FPU stack while spilling fZ to [esp+0x8], doubles each term via fadd st(0), st, and negates all three components with fchs directly into the caller's return buffer.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
};

struct QuatWXYZ {
    float w, x, y, z;

    Vec3 GetZAxis() const {
        return Vec3(
            (w * y + x * z) * 2.0f,
            (z * y - x * w) * 2.0f,
            1.0f - (y * y + x * x) * 2.0f);
    }
};

class CRenderCamera {
public:
    unsigned char m_pad00[0x88];
    QuatWXYZ m_qOrientation;

    Vec3 GetViewDirection() const;
};

Vec3 CRenderCamera::GetViewDirection() const {
    return -m_qOrientation.GetZAxis();
}
