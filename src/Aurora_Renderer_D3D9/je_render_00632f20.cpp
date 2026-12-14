// Function: je_render_00632f20
// Address:  0x00632f20 (479 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:37:02.127Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00632f20
/*
 * Notes:
 * Computes a bounding sphere (centroid and maximum vertex distance) for a 4-vertex CQuadPatch in the Aurora renderer (Aurora_Renderer_D3D9.cpp).
 * 
 * Parameters & Layout:
 * - __thiscall member function taking (Vec3& rCenter, float& rRadius), cleaning 8 bytes on return (ret 0x8).
 * - CQuadPatch: SQuadVertex m_aVertices[4] (stride 0x18; Vec3 m_vPos at +0x08 within each vertex, so positions sit at +0x08, +0x20, +0x38, and +0x50).
 * 
 * Algorithm & Side Effects:
 * 1. Copies the four vertex positions v0..v3 into local Vec3 variables.
 * 2. Computes the centroid rCenter = (v0 + v1 + v2 + v3) / 4.0f via inline Vec3 operator+ and out-of-line operator/(const Vec3&, float) (0x4185c0).
 * 3. Initializes rRadius = 0.0f, then sequentially updates rRadius = max(VectorLength(v_i - rCenter), rRadius) for i = 0, 1, 2, 3 using VectorLength (0x5c09a0).
 * 
 * Compiler Codegen Notes:
 * - The MaxFloat(a, b) ternary (a < b) ? b : a emits fcom [edi]; fnstsw ax; test ah, 0x5; jp followed by fstp st(0); fld [edi] on the first three updates and mov edx,[edi]; fstp st(0); mov [edi],edx on the final update.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    Vec3(const Vec3& r) : x(r.x), y(r.y), z(r.z) {}
};

static inline Vec3 operator+(const Vec3& a, const Vec3& b) {
    return Vec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

static inline Vec3 operator-(const Vec3& a, const Vec3& b) {
    return Vec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

extern Vec3 operator/(const Vec3& v, float fDiv);
extern float VectorLength(const Vec3& v);

struct SQuadVertex {
    unsigned char m_pad00[0x8];
    Vec3 m_vPos;
    unsigned char m_pad14[0x4];
};

class CQuadPatch {
public:
    SQuadVertex m_aVertices[4];

    void ComputeBoundingSphere(Vec3& rCenter, float& rRadius);
};

void CQuadPatch::ComputeBoundingSphere(Vec3& rCenter, float& rRadius) {
    Vec3 v0 = m_aVertices[0].m_vPos;
    Vec3 v1 = m_aVertices[1].m_vPos;
    Vec3 v2 = m_aVertices[2].m_vPos;
    Vec3 v3 = m_aVertices[3].m_vPos;

    rCenter = (v0 + v1 + v2 + v3) / 4.0f;
    rRadius = 0.0f;

    float d0 = VectorLength(v0 - rCenter);
    rRadius = (d0 < rRadius) ? rRadius : d0;
    float d1 = VectorLength(v1 - rCenter);
    rRadius = (d1 < rRadius) ? rRadius : d1;
    float d2 = VectorLength(v2 - rCenter);
    rRadius = (d2 < rRadius) ? rRadius : d2;
    float d3 = VectorLength(v3 - rCenter);
    rRadius = (d3 < rRadius) ? rRadius : d3;
}
