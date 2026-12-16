// Function: je_render_005e34d0
// Address:  0x005e34d0 (1665 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:36:55.848Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e34d0
/*
 * Notes:
 * PartCollisionLozenge::UpdatePos() (VA 0x005e34d0, 1,665 bytes, Aurora_Renderer_D3D9.cpp / Cloth & DanglyBone Collision subsystem) updates the world-space parallelogram geometry, unit surface normal, and frame-to-frame center displacement vector of a lozenge (planar quad) collision primitive attached to an animated model node. Calling convention: __thiscall (`this` in ECX -> ESI; 0 stack arguments; `ret`; 0x84-byte local frame with ebx/esi/edi saved). Struct layouts: PartCollisionLozenge: vtable+0x0c GetWorldTransform(CVector3*, CQuaternion*), +0x04 MdlNode* m_pMdlNode, +0x38 CModel* m_pModel (+0x238 float m_fScale), +0x50 CVector3 m_vDelta (center displacement), +0x6c CCollisionQuad m_quad (4 CVector3 corners), +0x9c CVector3 m_vNormal. MdlNodeCollisionLozenge: +0x3c m_vCorner0, +0x54 m_vCorner1, +0x60 m_vCorner2. CQuaternion: 16 bytes { float w, x, y, z } with scalar w first, identity-initialized to (1, 0, 0, 0). Callees: CCollisionQuad::GetVertex (0x005d6290), MdlNode::AsMdlNodeCollisionLozenge (0x0059d0b0), CCollisionQuad::SetFromThreeCorners (0x005d5430), CrossProduct (0x005c0c00), and CVector3::Normalize (0x005c0a70). Algorithm & edge cases: defaults scale to 1.0f when m_pModel is null; snapshots old diagonal sum vOldSum = m_quad.GetVertex(0) + m_quad.GetVertex(2); queries world transform via GetWorldTransform(&vWorldPos, &qWorldRot); transforms the three local lozenge corners via unit-quaternion rotation (skipping the 9-product rotation block on the w == +-1.0f identity fast path), uniform scaling by fScale, and translation by vWorldPos; rebuilds the 4-corner parallelogram via SetFromThreeCorners(v0, v1, v2), computes normalized CrossProduct(v1 - v0, v2 - v0) into m_vNormal, and records m_vDelta = ((v1 + v0) - vOldSum) * 0.5f. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen rationale: declaring uninitialized vOldSum before the zero-initialized corner vectors, using a free `inline CVector3 operator+(const CVector3&, const CVector3&)`, returning `CVector3(...)` directly from `__forceinline CQuaternion::Rotate` (keeping r.z live in ST(0) across the identity branch merge), and assigning `vNewSum = v1 + v0` (reusing v2's dead slot [esp+0x3c..0x44]) reproduces all 470 instructions, quaternion spill slots, and the 0x84-byte frame 100% byte-for-byte.
 */

#include "je_common.h"

struct CVector3 {
    float x, y, z;
    CVector3() {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    CVector3 operator-(const CVector3& o) const { return CVector3(x - o.x, y - o.y, z - o.z); }
    CVector3 operator*(float s) const { return CVector3(x * s, y * s, z * s); }
    void Normalize();
};

inline CVector3 operator+(const CVector3& a, const CVector3& b) {
    return CVector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

CVector3 __cdecl CrossProduct(const CVector3& a, const CVector3& b);

struct CQuaternion {
    float w, x, y, z;
    CQuaternion() {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
        w = 1.0f;
    }

    __forceinline CVector3 Rotate(const CVector3& v) const {
        if (w == 1.0f || w == -1.0f) {
            return v;
        }
        float xx = x * x;
        float yy = y * y;
        float zz = z * z;
        float xy = y * x;
        float xz = z * x;
        float wx = w * x;
        float yz = z * y;
        float wy = y * w;
        float wz = z * w;
        return CVector3(
            2.0f * ((xy - wz) * v.y + (wy + xz) * v.z - (zz + yy) * v.x) + v.x,
            2.0f * ((yz - wx) * v.z - (zz + xx) * v.y + (wz + xy) * v.x) + v.y,
            2.0f * ((yz + wx) * v.y - (yy + xx) * v.z + (xz - wy) * v.x) + v.z
        );
    }
};

struct MdlNodeCollisionLozenge {
    uint8_t m_pad00[0x3c];
    CVector3 m_vCorner0;
    uint8_t m_pad48[0x0c];
    CVector3 m_vCorner1;
    CVector3 m_vCorner2;
};

struct MdlNode {
    MdlNodeCollisionLozenge* AsMdlNodeCollisionLozenge();
};

struct CModel {
    uint8_t m_pad00[0x238];
    float m_fScale;
};

struct CCollisionQuad {
    CVector3 m_vVerts[4];
    const CVector3& GetVertex(int nIndex) const;
    void SetFromThreeCorners(const CVector3& v0, const CVector3& v1, const CVector3& v2);
};

class PartCollisionLozenge {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void GetWorldTransform(CVector3* pPos, CQuaternion* pRot);

    MdlNode* m_pMdlNode;
    uint8_t m_pad08[0x30];
    CModel* m_pModel;
    uint8_t m_pad3c[0x14];
    CVector3 m_vDelta;
    uint8_t m_pad5c[0x10];
    CCollisionQuad m_quad;
    CVector3 m_vNormal;

    void UpdatePos();
};

void PartCollisionLozenge::UpdatePos() {
    CVector3 vOldSum;
    CVector3 v0(0.0f, 0.0f, 0.0f);
    CVector3 v1(0.0f, 0.0f, 0.0f);
    CVector3 v2(0.0f, 0.0f, 0.0f);
    CVector3 vWorldPos(0.0f, 0.0f, 0.0f);
    CQuaternion qWorldRot;
    float fScale = m_pModel ? m_pModel->m_fScale : 1.0f;
    vOldSum = m_quad.GetVertex(0) + m_quad.GetVertex(2);

    GetWorldTransform(&vWorldPos, &qWorldRot);

    v0 = qWorldRot.Rotate(m_pMdlNode->AsMdlNodeCollisionLozenge()->m_vCorner0) * fScale + vWorldPos;
    v1 = qWorldRot.Rotate(m_pMdlNode->AsMdlNodeCollisionLozenge()->m_vCorner1) * fScale + vWorldPos;
    v2 = qWorldRot.Rotate(m_pMdlNode->AsMdlNodeCollisionLozenge()->m_vCorner2) * fScale + vWorldPos;

    m_quad.SetFromThreeCorners(v0, v1, v2);
    m_vNormal = CrossProduct(v1 - v0, v2 - v0);
    m_vNormal.Normalize();

    CVector3 vNewSum;
    vNewSum = v1 + v0;
    m_vDelta = (vNewSum - vOldSum) * 0.5f;
}
