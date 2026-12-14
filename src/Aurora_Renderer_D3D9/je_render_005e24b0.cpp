// Function: je_render_005e24b0
// Address:  0x005e24b0 (483 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:56:38.798Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e24b0
/*
 * Notes:
 * Computes the outward unit surface normal at a query point relative to a 3D capsule / line segment primitive defined by endpoints m_vStart and m_vEnd (CCapsulePrimitive::ComputeSurfaceNormal, Aurora_Renderer_D3D9.cpp).
 * 
 * Parameters & ABI:
 * - __thiscall member function taking `this` in ECX, hidden caller-allocated Vec3 return pointer at [esp+0x4], and `const Vec3& vPoint` at [esp+0x8] (`ret 0x8`).
 * 
 * Key Struct Offsets:
 * - +0x44: Vec3 m_vStart (capsule segment start point)
 * - +0x6c: Vec3 m_vEnd (capsule segment end point)
 * - Global g_vUnitZ (0x0075d0e4): fallback unit Z normal (0.0f, 0.0f, 1.0f)
 * 
 * Algorithm & Edge Cases:
 * 1. Computes vFromStart = vPoint - m_vStart and vAxis = m_vEnd - m_vStart, then measures fLen = VectorLength(vAxis) (0x005c09a0).
 * 2. Degenerate segment fallback (fLen < 0.001f): treats the capsule as a sphere centered at m_vStart; returns g_vUnitZ if |vFromStart| < 0.001f, else vFromStart / |vFromStart| via operator/ (0x004185c0).
 * 3. Normalizes vAxis /= fLen (0x005c0cc0) and projects vFromStart onto vAxis via Dot(vFromStart, vAxis):
 *    - If projection < 0.0f, keeps vFromStart (closest point is m_vStart).
 *    - If projection > fLen, sets vFromStart = vPoint - m_vEnd (closest point is m_vEnd).
 *    - Otherwise subtracts the axial component vAxis * Dot(vFromStart, vAxis) to obtain the radial vector.
 * 4. Normalizes the resulting radial/endpoint vector, returning g_vUnitZ if its length is below 0.001f.
 * 
 * Codegen Notes:
 * - Combining a single reused `float fLen` with `float fDot = Dot(vFromStart, vAxis)` for the range checks and `Dot(vFromStart, vAxis)` in the radial subtraction keeps both x87 copies live on the FPU stack (`fld st(0)`, `fcomp`, `fstp st(0); fstp st(0)`) and matches all 151/151 instructions.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    Vec3 operator-(const Vec3& rhs) const {
        return Vec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    Vec3 operator*(float s) const {
        return Vec3(x * s, y * s, z * s);
    }
    void operator/=(float s);
};

static inline float Dot(const Vec3& a, const Vec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

extern Vec3 __cdecl operator/(const Vec3& v, float s);
extern float __cdecl VectorLength(const Vec3& v);
extern Vec3 g_vUnitZ;

class CCapsulePrimitive {
public:
    unsigned char m_pad00[0x44];
    Vec3 m_vStart;
    unsigned char m_pad50[0x1C];
    Vec3 m_vEnd;

    Vec3 ComputeSurfaceNormal(const Vec3& vPoint);
};

Vec3 CCapsulePrimitive::ComputeSurfaceNormal(const Vec3& vPoint) {
    Vec3 vFromStart = vPoint - m_vStart;
    Vec3 vAxis = m_vEnd - m_vStart;

    float fLen = VectorLength(vAxis);
    if (fLen < 0.001f) {
        fLen = VectorLength(vFromStart);
        if (fLen < 0.001f) {
            return g_vUnitZ;
        }
        return vFromStart / fLen;
    }

    vAxis /= fLen;
    float fDot = Dot(vFromStart, vAxis);
    if (fDot < 0.0f) {
    } else if (fDot > fLen) {
        vFromStart = vPoint - m_vEnd;
    } else {
        vFromStart = vFromStart - vAxis * Dot(vFromStart, vAxis);
    }

    fLen = VectorLength(vFromStart);
    if (fLen < 0.001f) {
        return g_vUnitZ;
    }
    return vFromStart / fLen;
}
