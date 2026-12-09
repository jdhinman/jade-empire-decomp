// Function: je_crt_00430950
// Address:  0x00430950 (578 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:23:37.071Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00430950
/*
 * Notes:
 * CSpatialFrame::WorldToLocal(const CVec3& vWorldPos) converts a 3D world-space position into the local coordinate frame of a spatial transform/collision volume, returning the resulting CVec3 by value via hidden sret pointer.
 * 
 * Parameters and struct layout:
 * - `this` (`CSpatialFrame*` in `ecx`/`esi`): `m_bIsWorldSpace` (+0x04, `int`), `m_vOrigin` (+0x20, `CVec3`), `m_vPivot` (+0x2C, `CVec3`), `m_qOrientation` (+0x38, `CQuaternion` stored as `(w, x, y, z)`), and `m_pNode` (+0x4C, `CAurTransformNode*` holding `ITransformHelper* m_pTransform` at `+0x48`).
 * - `vWorldPos` (`const CVec3&`): input world-space point.
 * 
 * Algorithm and side effects:
 * 1. Lazily initializes two function-local static temporaries guarded by bitmask flags: `static CQuaternion s_qTemp` (identity `(1,0,0,0)`) and `static CVec3 s_vTemp` (zero vector).
 * 2. If `m_bIsWorldSpace != 0`, returns `vWorldPos` unchanged.
 * 3. If `m_pNode` and `m_pNode->m_pTransform` are non-null, copies `vWorldPos` into `s_vTemp`, invokes virtual slot `+0x08` (`TransformWorldToLocal(&s_vTemp, &s_qTemp)`), and returns `s_vTemp`.
 * 4. Otherwise computes `vRel = vWorldPos - m_vOrigin`, inverts `m_qOrientation` via `InvertQuaternion` (negating `w`), rotates `vRel` using the expanded unit-quaternion rotation formula (with an identity fast-path when `q.w == 1.0f || q.w == -1.0f`), and subtracts `m_vPivot`.
 * 
 * Codegen notes:
 * - `CQuaternion` default ctor sets `x = y = z = 0.0f; w = 1.0f;`, matching the exact reverse static initialization store order (`z, y, x, w`). Comparing `q.w == 1.0f || q.w == -1.0f` lowers directly to integer `cmp` against `0x3F800000` and `0xBF800000`, and returning `CVec3(...)` inline keeps the stack frame at `0x28`.
 */

#include "je_common.h"

struct CVec3 {
    float x, y, z;

    CVec3() : x(0.0f), y(0.0f), z(0.0f) {}
    CVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    __forceinline CVec3 operator-(const CVec3& rhs) const {
        return CVec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

struct CQuaternion {
    float w, x, y, z;

    CQuaternion() {
        x = y = z = 0.0f;
        w = 1.0f;
    }
    CQuaternion(float _w, float _x, float _y, float _z) : w(_w), x(_x), y(_y), z(_z) {}
};

CQuaternion InvertQuaternion(const CQuaternion& q);

static __forceinline CVec3 RotateVector(const CQuaternion& q, const CVec3& v) {
    if (q.w == 1.0f || q.w == -1.0f) {
        return v;
    }

    float xx = q.x * q.x;
    float yy = q.y * q.y;
    float zz = q.z * q.z;
    float xy = q.y * q.x;
    float xz = q.z * q.x;
    float xw = q.x * q.w;
    float yz = q.z * q.y;
    float yw = q.y * q.w;
    float zw = q.z * q.w;

    return CVec3(
        (((yw + xz) * v.z - (zz + yy) * v.x) + (xy - zw) * v.y) * 2.0f + v.x,
        (((yz - xw) * v.z - (zz + xx) * v.y) + (zw + xy) * v.x) * 2.0f + v.y,
        (((yz + xw) * v.y - (yy + xx) * v.z) + (xz - yw) * v.x) * 2.0f + v.z);
}

struct ITransformHelper {
    virtual void Unused0();
    virtual void Unused1();
    virtual void TransformWorldToLocal(CVec3* pPos, CQuaternion* pOrient);
};

struct CAurTransformNode {
    uint8_t m_pad00[0x48];
    ITransformHelper* m_pTransform; // +0x48
};

struct CSpatialFrame {
    uint8_t m_pad00[0x04];
    int m_bIsWorldSpace;            // +0x04
    uint8_t m_pad08[0x18];
    CVec3 m_vOrigin;                // +0x20
    CVec3 m_vPivot;                 // +0x2C
    CQuaternion m_qOrientation;     // +0x38
    uint8_t m_pad48[0x04];
    CAurTransformNode* m_pNode;     // +0x4C

    CVec3 WorldToLocal(const CVec3& vWorldPos);
};

CVec3 CSpatialFrame::WorldToLocal(const CVec3& vWorldPos) {
    static CQuaternion s_qTemp;
    static CVec3 s_vTemp;

    if (m_bIsWorldSpace != 0) {
        return vWorldPos;
    }

    if (m_pNode) {
        ITransformHelper* pTransform = m_pNode->m_pTransform;
        if (pTransform) {
            s_vTemp = vWorldPos;
            pTransform->TransformWorldToLocal(&s_vTemp, &s_qTemp);
            return s_vTemp;
        }
    }

    CVec3 vRel = vWorldPos - m_vOrigin;
    return RotateVector(InvertQuaternion(m_qOrientation), vRel) - m_vPivot;
}
