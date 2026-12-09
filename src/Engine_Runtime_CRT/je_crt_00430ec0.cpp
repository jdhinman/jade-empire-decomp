// Function: je_crt_00430ec0
// Address:  0x00430ec0 (611 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:25:39.972Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00430ec0
/*
 * Notes:
 * CSpatialFrame::WorldToLocalVector(const CVec3& vWorldDir) rotates a 3D world-space direction vector into the local orientation of a spatial frame (without applying origin or pivot translation), returning CVec3 by value via hidden sret pointer.
 * 
 * Parameters and struct layout:
 * - `this` (`CSpatialFrame*` in `ecx`): `m_bIsWorldSpace` (+0x04, `int`), `m_qOrientation` (+0x38, `CQuaternion (w, x, y, z)`), and `m_pNode` (+0x4C, `CAurTransformNode*`).
 * - `CAurTransformNode+0x48` (`ITransformHelper*`): contains `CQuaternion m_qWorldOrient` at `+0x14`.
 * - `vWorldDir` (`const CVec3&`): input world-space direction vector.
 * 
 * Algorithm and side effects:
 * 1. If `m_bIsWorldSpace != 0`, returns `vWorldDir` unchanged via the shared identity epilogue.
 * 2. If `m_pNode` and `m_pNode->m_pTransform` are non-null, inverts `pTransform->m_qWorldOrient` via `InvertQuaternion` (negating `w`) and rotates `vWorldDir` using the expanded unit-quaternion rotation formula.
 * 3. Otherwise inverts `m_qOrientation` via `InvertQuaternion` and rotates `vWorldDir`.
 * 4. Both rotation sites short-circuit to the shared identity epilogue when `q.w == 1.0f || q.w == -1.0f`.
 * 
 * Codegen notes:
 * - Giving `CQuaternion` a user-declared constructor (`CQuaternion() {}`) makes it non-POD under MSVC 7.1, preventing scalar copy-out of `InvertQuaternion`'s sret return value, preserving integer `cmp DWORD PTR [eax], 0x3F800000`/`0xBF800000`, and matching the exact `0x34` stack frame and all 192 instructions.
 */

#include "je_common.h"

struct CVec3 {
    float x, y, z;

    CVec3() {}
    CVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

struct CQuaternion {
    float w, x, y, z;

    CQuaternion() {}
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
        v.x + 2.0f * (-(yy + zz) * v.x + (xy - zw) * v.y + (xz + yw) * v.z),
        (((yz - xw) * v.z - (zz + xx) * v.y) + (zw + xy) * v.x) * 2.0f + v.y,
        (((yz + xw) * v.y - (yy + xx) * v.z) + (xz - yw) * v.x) * 2.0f + v.z);
}

struct ITransformHelper {
    uint8_t m_pad00[0x08];
    CVec3 m_vWorldPos;          // +0x08
    CQuaternion m_qWorldOrient; // +0x14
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

    CVec3 WorldToLocalVector(const CVec3& vWorldDir);
};

CVec3 CSpatialFrame::WorldToLocalVector(const CVec3& vWorldDir) {
    if (m_bIsWorldSpace != 0) {
        return vWorldDir;
    }

    if (m_pNode) {
        ITransformHelper* pTransform = m_pNode->m_pTransform;
        if (pTransform) {
            return RotateVector(InvertQuaternion(pTransform->m_qWorldOrient), vWorldDir);
        }
    }

    return RotateVector(InvertQuaternion(m_qOrientation), vWorldDir);
}
