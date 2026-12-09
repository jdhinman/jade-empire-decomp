// Function: je_crt_00431130
// Address:  0x00431130 (620 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:26:31.930Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00431130
/*
 * Notes:
 * CSpatialFrame::LocalToWorldVector(const CVec3& vLocalDir) rotates a 3D local-space direction vector into world space using either the attached node transform's world orientation or the frame's own orientation quaternion, returning CVec3 by value via hidden sret pointer.
 * 
 * Parameters and struct layout:
 * - `this` (`CSpatialFrame*` in `ecx`): `m_bIsWorldSpace` (+0x04, `int`), `m_qOrientation` (+0x38, `CQuaternion (w, x, y, z)`), and `m_pNode` (+0x4C, `CAurTransformNode*`).
 * - `CAurTransformNode+0x48` (`ITransformHelper*`): contains `CQuaternion m_qWorldOrient` at `+0x14`.
 * - `vLocalDir` (`const CVec3&`): input local-space direction vector.
 * 
 * Algorithm and side effects:
 * 1. Pure, zero-call math routine with no memory writes outside the sret output. If `m_bIsWorldSpace != 0`, copies and returns `vLocalDir` immediately.
 * 2. If `m_pNode` and `m_pNode->m_pTransform` are non-null, rotates `vLocalDir` by `pTransform->m_qWorldOrient`.
 * 3. Otherwise rotates `vLocalDir` by `m_qOrientation`.
 * 4. Both inlined `CQuaternion::Rotate` sites short-circuit when `w == 1.0f || w == -1.0f` and otherwise expand the unit-quaternion rotation formula, sharing the final sret store epilogue.
 * 
 * Codegen notes:
 * - Implementing rotation as an inline member method `CQuaternion::Rotate(const CVec3&) const` matches MSVC 7.1's `SymCmp` commutative operand ordering for `fld/fmul` on `w * {x, y, z}` across both call sites (`0x24` frame, 192/192 instructions).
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

    __forceinline CVec3 Rotate(const CVec3& v) const {
        if (w == 1.0f || w == -1.0f) {
            return v;
        }

        float xx = x * x;
        float yy = y * y;
        float zz = z * z;
        float xy = y * x;
        float xz = z * x;
        float xw = x * w;
        float yz = z * y;
        float yw = y * w;
        float zw = z * w;

        return CVec3(
            v.x + 2.0f * (-(yy + zz) * v.x + (xy - zw) * v.y + (xz + yw) * v.z),
            (((yz - xw) * v.z - (zz + xx) * v.y) + (zw + xy) * v.x) * 2.0f + v.y,
            (((yz + xw) * v.y - (yy + xx) * v.z) + (xz - yw) * v.x) * 2.0f + v.z);
    }
};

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

    CVec3 LocalToWorldVector(const CVec3& vLocalDir);
};

CVec3 CSpatialFrame::LocalToWorldVector(const CVec3& vLocalDir) {
    if (m_bIsWorldSpace != 0) {
        return vLocalDir;
    }

    if (m_pNode) {
        ITransformHelper* pTransform = m_pNode->m_pTransform;
        if (pTransform) {
            return pTransform->m_qWorldOrient.Rotate(vLocalDir);
        }
    }

    return m_qOrientation.Rotate(vLocalDir);
}
