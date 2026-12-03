// Function: je_render_005e17c0
// Address:  0x005e17c0 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:38:50.404Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e17c0
/*
 * Notes:
 * Purpose: Computes an axis-aligned bounding box (AABB) minimum and maximum corner pair centered on a render object's 3D position vector in Aurora_Renderer_D3D9.cpp, expanded uniformly along X, Y, and Z by the scalar radius/half-extent fRadius.
 * 
 * Struct Layout: The receiver (ecx = this) stores a 3-float position vector m_vCenter at offset +0x44 (x at +0x44, y at +0x48, z at +0x4c). The preceding 0x44 bytes are untouched by this method.
 * 
 * ABI & Stack Frame: __thiscall member function taking three stack arguments (Vec3* pOutMin, Vec3* pOutMax, float fRadius) with callee stack cleanup (ret 0xc). Allocates a 0x18-byte (24-byte) local frame for two 12-byte Vec3 return temporaries: esp+0x00..0x08 holds the result of operator-/operator+, and esp+0x0c..0x14 holds the result of Vec3(1.0f, 1.0f, 1.0f) * fRadius.
 * 
 * Codegen Rationale: Under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR-), passing a plain Vec3(fRadius, fRadius, fRadius) is copy-propagated directly to the parameter slot (yielding a 0xc frame and 35 instructions). Scaling a unit diagonal vector (Vec3(1.0f, 1.0f, 1.0f) * fRadius) in both statements preserves the 0x18 frame, loads fRadius once onto the x87 stack, folds away the multiply-by-1.0f instructions, and reproduces the exact x87 register duplication and spills at [esp+0x10]/[esp+0x14] across all 46 instructions.
 * 
 * Edge Cases: Neither pOutMin nor pOutMax is null-checked. Passing a negative fRadius produces an inverted box (min > max). Because m_vCenter is re-read from memory for the second expression, aliasing pOutMin with &m_vCenter would shift the center used to compute *pOutMax.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    Vec3 operator*(float s) const {
        return Vec3(x * s, y * s, z * s);
    }
    Vec3 operator-(const Vec3& rhs) const {
        return Vec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    Vec3 operator+(const Vec3& rhs) const {
        return Vec3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
};

class CBoxNode {
public:
    uint8_t m_pad[0x44];
    Vec3 m_vCenter;

    void sub_005e17c0(Vec3* pOutMin, Vec3* pOutMax, float fRadius);
};

void CBoxNode::sub_005e17c0(Vec3* pOutMin, Vec3* pOutMax, float fRadius) {
    *pOutMin = m_vCenter - Vec3(1.0f, 1.0f, 1.0f) * fRadius;
    *pOutMax = m_vCenter + Vec3(1.0f, 1.0f, 1.0f) * fRadius;
}
