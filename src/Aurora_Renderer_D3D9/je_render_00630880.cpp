// Function: je_render_00630880
// Address:  0x00630880 (1301 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:24.602Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00630880
/*
 * Notes:
 * Transforms a renderer target object's two 3D positions and one 3D direction vector from a source rigid-body frame into a destination rigid-body frame (Aurora_Renderer_D3D9.cpp, VA 0x00630880). Struct layout on `this` (ECX): offset +0x184 `m_vDstPos` (Vec3, destination translation), +0x190 `m_vSrcPos` (Vec3, source translation), +0x19C `m_qDstRot` (Quat, w/x/y/z destination orientation), and +0x1AC `m_qSrcRot` (Quat, w/x/y/z source orientation). Struct layout on `target` (stack arg 1, `[esp+0x48]`): offset +0x08 `m_vPos08` (Vec3), +0x14 `m_vPos14` (Vec3), and +0x5C `m_vDir5C` (Vec3, direction rotated without translation). Algorithm: computes relative rotation `q = m_qDstRot * QuatInverse(m_qSrcRot)` via `__cdecl` sret callee `je_render_005c1070`, then updates `m_vPos14` and `m_vPos08` as `(q * (pos - m_vSrcPos)) + m_vDstPos` and rotates `m_vDir5C` in place as `q * m_vDir5C`. ABI/codegen rationale: defining `operator-`, `operator+`, `operator*(Quat, Quat)`, and `operator*(Quat, Vec3)` as `__forceinline` free functions produces the exact MSVC .NET 2003 x87 canonical operand ordering (`fld [esi+0x19c]; fmul [eax]` across all 16 quaternion multiply terms), identical stack spill slot assignments across all three inlined rotations (`esp+0x4`/`esp+0xc` swap between block 1 and blocks 2-3), and the exact `-(yy + zz) * v.x + (xy - zw) * v.y + (xz + yw) * v.z` scheduling per block. Edge cases: quaternion rotation short-circuits when `q.w == 1.0f || q.w == -1.0f` (identity/negated-identity unit quaternion), returning the input vector unchanged without computing quadratic terms; assumes unit-length quaternions for exact orthogonality and does not guard against a null `target` pointer.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() {}
    __forceinline Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

__forceinline Vec3 operator-(const Vec3 &a, const Vec3 &b) { return Vec3(a.x - b.x, a.y - b.y, a.z - b.z); }
__forceinline Vec3 operator+(const Vec3 &a, const Vec3 &b) { return Vec3(a.x + b.x, a.y + b.y, a.z + b.z); }

struct Quat {
    float w, x, y, z;
    Quat() {}
    __forceinline Quat(float fw, float fx, float fy, float fz) : w(fw), x(fx), y(fy), z(fz) {}
};

__forceinline Quat operator*(const Quat &a, const Quat &b) {
    return Quat(
        a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z,
        a.x * b.w + a.w * b.x + a.y * b.z - a.z * b.y,
        a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
        a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w
    );
}

__forceinline Vec3 operator*(const Quat &q, const Vec3 &v) {
    if (q.w == 1.0f || q.w == -1.0f) {
        return v;
    }
    float xx = q.x * q.x;
    float yy = q.y * q.y;
    float zz = q.z * q.z;
    float xy = q.x * q.y;
    float xz = q.x * q.z;
    float xw = q.x * q.w;
    float yz = q.y * q.z;
    float yw = q.y * q.w;
    float zw = q.z * q.w;
    return Vec3(
        v.x + 2.0f * (-(yy + zz) * v.x + (xy - zw) * v.y + (xz + yw) * v.z),
        v.y + 2.0f * ((yz - xw) * v.z - (xx + zz) * v.y + (xy + zw) * v.x),
        v.z + 2.0f * ((yz + xw) * v.y - (xx + yy) * v.z + (xz - yw) * v.x)
    );
}

extern Quat QuatInverse(const Quat &q);

struct TransformTarget {
    uint8_t pad00[0x08];
    Vec3 m_vPos08;
    Vec3 m_vPos14;
    uint8_t pad20[0x3c];
    Vec3 m_vDir5C;
};

struct RendererTransform {
    uint8_t pad000[0x184];
    Vec3 m_vDstPos;
    Vec3 m_vSrcPos;
    Quat m_qDstRot;
    Quat m_qSrcRot;

    void sub_00630880(TransformTarget *target);
};

void RendererTransform::sub_00630880(TransformTarget *target) {
    Quat q = m_qDstRot * QuatInverse(m_qSrcRot);
    target->m_vPos14 = (q * (target->m_vPos14 - m_vSrcPos)) + m_vDstPos;
    target->m_vPos08 = (q * (target->m_vPos08 - m_vSrcPos)) + m_vDstPos;
    target->m_vDir5C = q * target->m_vDir5C;
}
