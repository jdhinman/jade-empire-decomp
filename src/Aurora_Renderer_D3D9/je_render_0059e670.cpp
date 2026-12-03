// Function: je_render_0059e670
// Address:  0x0059e670 (1076 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:17:29.423Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059e670
/*
 * Notes:
 * World-to-local hierarchical transform method (`__thiscall`, 2 pointer args, `ret 0x8`, 359 instructions, VA 0x0059E670) on an Aurora/Odyssey scene-graph node (`AurNode`). Given an in-out world-space position (`AurVec3* pos`) and orientation (`AurQuat* ori`, layout `{w, x, y, z}`), the method transforms both into this node's local coordinate frame. Hierarchy traversal and struct offsets: `AurNode` stores `m_vPosition` at `+0x08`, `m_qOrientation` at `+0x14`, `m_fScale` at `+0x24`, `m_pParent` at `+0x34`, and `m_pModel` at `+0x38`. If `m_pParent != nullptr`, it recursively invokes vtable slot `+0x08` on `m_pParent` and captures `m_pParent->m_fScale`. Otherwise, if `m_pModel != nullptr`, it applies the model's inverse transform using `AurModel::m_vPosition` (`+0x78`), `AurModel::m_qOrientation` (`+0x84`), and `AurModel::m_fScale` (`+0x238`), keeping default scale `1.0f` when both parent and model pointers are null. It then applies this node's own inverse orientation (`Conjugate(m_qOrientation) * (*ori)`) and inverse translation/rotation (`RotateVec(Conjugate(m_qOrientation), *pos - m_vPosition)`), and finally scales `*pos` by `1.0f / fScale` via `AurVec3::Scale`. ABI and codegen notes: `Conjugate` is an external `__cdecl` function returning a 16-byte `AurQuat` by value via hidden sret pointer, allowing MSVC 2003 `/O2` to defer stack cleanup across each pair of `Conjugate` calls into a single `add esp, 0x10` while keeping the local frame at `0x2c` bytes. The identity fast path (`q.w != 1.0f && q.w != -1.0f`) lowers directly to IEEE-754 dword comparisons `cmp DWORD PTR [eax], 0x3f800000` and `0xbf800000` without FPU stalls. Edge case: a zero parent/model scale would divide by zero in `1.0f / fScale`.
 */

#include "je_common.h"

struct AurVec3 {
    float x, y, z;
    AurVec3() {}
    AurVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
    void Scale(float s);
};

__forceinline AurVec3 operator-(const AurVec3& a, const AurVec3& b) {
    return AurVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

struct AurQuat {
    float w, x, y, z;
    AurQuat() {}
    AurQuat(float _w, float _x, float _y, float _z) : w(_w), x(_x), y(_y), z(_z) {}
};

AurQuat Conjugate(const AurQuat& q);

__forceinline AurQuat operator*(const AurQuat& a, const AurQuat& b) {
    return AurQuat(
        a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z,
        a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
        a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
        a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w
    );
}

__forceinline AurVec3 RotateVec(const AurQuat& q, const AurVec3& v) {
    if (q.w != 1.0f && q.w != -1.0f) {
        float xx = q.x * q.x;
        float yy = q.y * q.y;
        float zz = q.z * q.z;
        float xy = q.x * q.y;
        float xz = q.x * q.z;
        float wx = q.w * q.x;
        float yz = q.y * q.z;
        float wy = q.w * q.y;
        float wz = q.w * q.z;
        return AurVec3(
            ((xy - wz) * v.y - (yy + zz) * v.x + (xz + wy) * v.z) * 2.0f + v.x,
            ((yz - wx) * v.z - (xx + zz) * v.y + (xy + wz) * v.x) * 2.0f + v.y,
            ((yz + wx) * v.y - (xx + yy) * v.z + (xz - wy) * v.x) * 2.0f + v.z
        );
    }
    return v;
}

struct AurModel {
    uint8_t pad00[0x78];
    AurVec3 m_vPosition;
    AurQuat m_qOrientation;
    uint8_t pad94[0x238 - 0x94];
    float m_fScale;
};

struct AurNode {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void je_render_0059e670(AurVec3* pos, AurQuat* ori);

    uint32_t m_unk04;
    AurVec3 m_vPosition;
    AurQuat m_qOrientation;
    float m_fScale;
    uint32_t m_unk28;
    uint32_t m_unk2c;
    uint32_t m_unk30;
    AurNode* m_pParent;
    AurModel* m_pModel;
};

void AurNode::je_render_0059e670(AurVec3* pos, AurQuat* ori) {
    float fScale = 1.0f;
    if (m_pParent != 0) {
        m_pParent->je_render_0059e670(pos, ori);
        fScale = m_pParent->m_fScale;
    } else if (m_pModel != 0) {
        *ori = Conjugate(m_pModel->m_qOrientation) * (*ori);
        *pos = RotateVec(Conjugate(m_pModel->m_qOrientation), *pos - m_pModel->m_vPosition);
        fScale = m_pModel->m_fScale;
    }
    *ori = Conjugate(m_qOrientation) * (*ori);
    *pos = RotateVec(Conjugate(m_qOrientation), *pos - m_vPosition);
    pos->Scale(1.0f / fScale);
}
