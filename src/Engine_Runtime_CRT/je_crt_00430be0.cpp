// Function: je_crt_00430be0
// Address:  0x00430be0 (671 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:24:51.789Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00430be0
/*
 * Notes:
 * CSpatialFrame::LocalToWorld(const CVec3& vLocalPos) transforms a 3D local-space position into world space using either an attached scene-node transform or the frame's own pivot, quaternion orientation, and origin, returning CVec3 by value via hidden sret pointer.
 * 
 * Parameters and struct layout:
 * - `this` (`CSpatialFrame*` in `ecx`): `m_bIsWorldSpace` (+0x04, `int`), `m_vOrigin` (+0x20, `CVec3`), `m_vPivot` (+0x2C, `CVec3`), `m_qOrientation` (+0x38, `CQuaternion (w, x, y, z)`), and `m_pNode` (+0x4C, `CAurTransformNode*`).
 * - `CAurTransformNode+0x48` (`ITransformHelper*`): embeds `CVec3 m_vWorldPos` (+0x08) and `CQuaternion m_qWorldOrient` (+0x14).
 * - `vLocalPos` (`const CVec3&`): input local-space point.
 * 
 * Algorithm and side effects:
 * 1. Pure, side-effect-free math function with zero external calls. If `m_bIsWorldSpace != 0`, copies and returns `vLocalPos` directly.
 * 2. If `m_pNode` and `m_pNode->m_pTransform` are non-null, rotates `vLocalPos` by `pTransform->m_qWorldOrient` and adds `pTransform->m_vWorldPos`.
 * 3. Otherwise translates `vLocalPos` by `m_vPivot`, rotates the shifted vector by `m_qOrientation`, and adds `m_vOrigin`.
 * 4. Both rotations short-circuit when `q.w == 1.0f || q.w == -1.0f` (identity quaternion fast path).
 * 
 * Codegen notes:
 * - Writing the X rotation component in standard algebraic order `v.x + 2.0f * (-(yy + zz) * v.x + (xy - zw) * v.y + (xz + yw) * v.z)` allows MSVC 7.1's x87 scheduler to match both inlined rotation blocks (100% across all 216 instructions, `0x28` frame).
 */

#include "je_common.h"

struct CVec3 {
    float x, y, z;

    CVec3() {}
    CVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    __forceinline CVec3 operator+(const CVec3& rhs) const {
        return CVec3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
};

struct CQuaternion {
    float w, x, y, z;
};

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

    CVec3 LocalToWorld(const CVec3& vLocalPos);
};

CVec3 CSpatialFrame::LocalToWorld(const CVec3& vLocalPos) {
    if (m_bIsWorldSpace != 0) {
        return vLocalPos;
    }

    if (m_pNode) {
        ITransformHelper* pTransform = m_pNode->m_pTransform;
        if (pTransform) {
            return RotateVector(pTransform->m_qWorldOrient, vLocalPos) + pTransform->m_vWorldPos;
        }
    }

    return RotateVector(m_qOrientation, vLocalPos + m_vPivot) + m_vOrigin;
}
