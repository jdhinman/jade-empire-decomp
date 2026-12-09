// Function: je_render_005a84f0
// Address:  0x005a84f0 (910 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:32:52.439Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a84f0
/*
 * Notes:
 * CSceneNode::ComputeBoundingSphere recursively computes the tight enclosing bounding sphere (center and radius in local node space) of an Aurora Engine scene-graph node and its enabled child hierarchy.
 * 
 * Classes & Parameters (__thiscall):
 * - CSceneNode: vtable +0x5C GetMeshData() returning CMeshGeom* (float m_fBoundingRadius at +0x124); vtable +0xB0 ComputeBoundingSphere(GameVec3*, float*); GameVec3 m_vPos at +0x08; GameQuat m_qRot at +0x14; unsigned char m_bIncludeChildren at +0x28; CSceneNode** m_pChildren at +0x2C; int m_nChildCount at +0x30; CModelOwner* m_pOwnerModel at +0x38 (-> CModelFlags* m_pFlags at +0x44 -> byte m_nFlags at +0x50, bit 0 enables mesh contribution).
 * - pOutCenter (GameVec3*): receives the merged sphere center in local node coordinates.
 * - pOutRadius (float*): receives the merged sphere radius.
 * 
 * Algorithm & Edge Cases:
 * 1. Initializes vCenter = (0, 0, 0) and fRadius = 0.0f. If GetMeshData() is non-null and bit 0 of m_pOwnerModel->m_pFlags->m_nFlags is set, seeds fRadius = pMesh->m_fBoundingRadius.
 * 2. When m_bIncludeChildren is nonzero, loops i = 0 .. m_nChildCount - 1:
 *    - Recursively computes each child's local sphere (vChildCenter, fChildRadius) and transforms vChildCenter into this node's space via RotateByQuat(child->m_qRot, vChildCenter) + child->m_vPos.
 *    - Computes fMaxR, fMinR, vMaxCenter, and inter-center distance fDist = VectorLength(vCenter - vChildCenter).
 *    - If !(fDist + fMinR <= fMaxR) and fDist != 0.0f (neither sphere contains the other), merges them along the connecting line using fMaxParam = fRadius / fDist, fMinParam = -fChildRadius / fDist, fMidParam = ((fMinParam + fMaxParam) + 1.0f) * 0.5f, fRadius = ((fMaxParam + 1.0f) - fMidParam) * fDist, and vCenter = (vCenter - vChildCenter) * fMidParam + vChildCenter.
 *    - Otherwise adopts the enclosing sphere (fRadius = fMaxR, vCenter = vMaxCenter).
 * 3. Writes *pOutCenter = vCenter and *pOutRadius = fRadius.
 * 
 * Compiler Codegen Details (MSVC 7.1 /O2):
 * - Exact 0x80-byte stack frame with lazy pushes of ebx/edi and ret 0x8.
 * - Using !(fDist + fMinR <= fMaxR) produces test ah, 0x41; jnp, while keeping fMaxParam and fMinParam separate and assigning fRadius before vCenter in the else branch reproduces all 251 instructions (910 bytes).
 */

#include "je_common.h"

struct GameVec3 {
    float x;
    float y;
    float z;

    GameVec3() : x(0.0f), y(0.0f), z(0.0f) {}
    GameVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

inline GameVec3 operator+(const GameVec3& a, const GameVec3& b) {
    return GameVec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline GameVec3 operator-(const GameVec3& a, const GameVec3& b) {
    return GameVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline GameVec3 operator*(const GameVec3& v, float s) {
    return GameVec3(v.x * s, v.y * s, v.z * s);
}

struct GameQuat {
    float w;
    float x;
    float y;
    float z;
};

__forceinline GameVec3 RotateByQuat(const GameQuat& q, const GameVec3& v) {
    if (q.w == 1.0f || q.w == -1.0f) {
        return v;
    }
    float fXX = q.x * q.x;
    float fYY = q.y * q.y;
    float fZZ = q.z * q.z;
    float fXY = q.y * q.x;
    float fXZ = q.z * q.x;
    float fWX = q.w * q.x;
    float fYZ = q.z * q.y;
    float fWY = q.w * q.y;
    float fWZ = q.w * q.z;

    return GameVec3(
        v.x + 2.0f * (-(fYY + fZZ) * v.x + (fXY - fWZ) * v.y + (fWY + fXZ) * v.z),
        v.y + 2.0f * ((fYZ - fWX) * v.z - (fXX + fZZ) * v.y + (fXY + fWZ) * v.x),
        v.z + 2.0f * ((fYZ + fWX) * v.y - (fXX + fYY) * v.z + (fXZ - fWY) * v.x)
    );
}

extern "C" float __cdecl VectorLength(const GameVec3& v);

struct CMeshGeom {
    unsigned int m_pad00[73];
    float m_fBoundingRadius;
};

struct CModelFlags {
    unsigned int m_pad00[20];
    unsigned char m_nFlags;
};

struct CModelOwner {
    unsigned int m_pad00[17];
    CModelFlags* m_pFlags;
};

class CSceneNode {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0c() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1c() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2c() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3c() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4c() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual CMeshGeom* GetMeshData() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6c() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc7c() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc84() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc8c() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc94() = 0;
    virtual void VFunc98() = 0;
    virtual void VFunc9c() = 0;
    virtual void VFunca0() = 0;
    virtual void VFunca4() = 0;
    virtual void VFunca8() = 0;
    virtual void VFuncac() = 0;
    virtual void ComputeBoundingSphere(GameVec3* pOutCenter, float* pOutRadius);

    unsigned int m_pad04;
    GameVec3 m_vPos;
    GameQuat m_qRot;
    unsigned int m_pad24;
    unsigned char m_bIncludeChildren;
    unsigned char m_pad29[3];
    CSceneNode** m_pChildren;
    int m_nChildCount;
    unsigned int m_pad34;
    CModelOwner* m_pOwnerModel;
};

void CSceneNode::ComputeBoundingSphere(GameVec3* pOutCenter, float* pOutRadius) {
    GameVec3 vCenter;
    float fRadius = 0.0f;

    CMeshGeom* pMesh = GetMeshData();
    if (pMesh != NULL && (m_pOwnerModel->m_pFlags->m_nFlags & 1)) {
        fRadius = pMesh->m_fBoundingRadius;
    }

    if (m_bIncludeChildren) {
        for (int i = 0; i < m_nChildCount; ++i) {
            GameVec3 vChildCenter;
            float fChildRadius = 0.0f;
            m_pChildren[i]->ComputeBoundingSphere(&vChildCenter, &fChildRadius);
            vChildCenter = RotateByQuat(m_pChildren[i]->m_qRot, vChildCenter) + m_pChildren[i]->m_vPos;

            float fMaxR = (fRadius < fChildRadius) ? fChildRadius : fRadius;
            float fMinR = (fRadius < fChildRadius) ? fRadius : fChildRadius;
            const GameVec3& vMaxCenter = (fRadius < fChildRadius) ? vChildCenter : vCenter;

            float fDist = VectorLength(vCenter - vChildCenter);
            if (!(fDist + fMinR <= fMaxR) && fDist != 0.0f) {
                float fMaxParam = fRadius / fDist;
                float fMinParam = -fChildRadius / fDist;
                float fMidParam = ((fMinParam + fMaxParam) + 1.0f) * 0.5f;
                fRadius = ((fMaxParam + 1.0f) - fMidParam) * fDist;
                vCenter = (vCenter - vChildCenter) * fMidParam + vChildCenter;
            } else {
                fRadius = fMaxR;
                vCenter = vMaxCenter;
            }
        }
    }

    *pOutCenter = vCenter;
    *pOutRadius = fRadius;
}
