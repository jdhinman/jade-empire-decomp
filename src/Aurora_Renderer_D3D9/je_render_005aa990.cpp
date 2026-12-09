// Function: je_render_005aa990
// Address:  0x005aa990 (863 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:36:55.828Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005aa990
/*
 * Notes:
 * CMeshRenderNode::ComputeCameraDepth transforms a render node's local axis-aligned bounding box into camera space to compute its minimum Z depth for translucent/depth sorting, then forwards the camera update to an attached sub-renderable if present.
 * 
 * Classes & Parameters (__thiscall):
 * - CMeshRenderNode: float m_fCameraDepth at +0x18; GameVec3 m_vWorldPos at +0x78; GameQuat m_qWorldRot at +0x84; GameVec3 m_vBoundsMin at +0x1D0; GameVec3 m_vBoundsMax at +0x1DC; CSubNode* m_pSubNode at +0x20C.
 * - CCamera: GameVec3 m_vWorldPos at +0x7C; GameQuat m_qWorldRot at +0x88.
 * - CSubNode: vtable +0x14 GetSubHolder() returning CSubHolder* (containing CInnerSubTarget* m_pInner at +0x14, whose vtable +0x268 is UpdateForCamera(CCamera*)).
 * 
 * Algorithm & Side Effects:
 * 1. Computes the relative orientation qRel = QuatConjugate(pCamera->m_qWorldRot) * m_qWorldRot and converts qRel into a 3x3 rotation matrix mRot via GameQuat::ToMatrix3x3.
 * 2. Rotates the local AABB (m_vBoundsMin, m_vBoundsMax) into (vBoxMin, vBoxMax) via TransformAABB.
 * 3. Translates the box into camera space by rotating (m_vWorldPos - pCamera->m_vWorldPos) with QuatConjugate(pCamera->m_qWorldRot) and adding the result to both vBoxMin and vBoxMax.
 * 4. If the transformed box straddles the camera Z=0 plane ((vBoxMin.z < 0 && vBoxMax.z > 0) || (vBoxMin.z > 0 && vBoxMax.z < 0)), sets m_fCameraDepth = 0.0f; otherwise sets m_fCameraDepth = min(fabs(vBoxMin.z), fabs(vBoxMax.z)).
 * 5. If m_pSubNode and m_pSubNode->GetSubHolder() are non-null, calls GetSubHolder()->GetInner()->UpdateForCamera(pCamera).
 * 
 * Compiler Codegen Details (MSVC 7.1 /O2):
 * - Exact 0x68-byte stack frame with ebx/esi/edi saved and ret 0x4.
 * - Scoping qRel so its 16-byte slot is shared with the second QuatConjugate temporary, writing qRel fields via member MulLeft, and accessing m_pInner via inline CSubHolder::GetInner() matches all 249 instructions (863 bytes).
 */

#include "je_common.h"
#include <math.h>

struct GameVec3 {
    float x;
    float y;
    float z;

    GameVec3() : x(0.0f), y(0.0f), z(0.0f) {}
    GameVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    GameVec3& operator+=(const GameVec3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
};

inline GameVec3 operator-(const GameVec3& a, const GameVec3& b) {
    return GameVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

struct GameMat3 {
    float m[9];
};

struct GameQuat {
    float w;
    float x;
    float y;
    float z;

    GameQuat() {}
    GameQuat(float fw, float fx, float fy, float fz) : w(fw), x(fx), y(fy), z(fz) {}

    void ToMatrix3x3(GameMat3* pOutMat) const;
    __forceinline void MulLeft(const GameQuat& a, GameQuat& out) const {
        out.w = a.w * w - a.x * x - a.y * y - a.z * z;
        out.x = a.y * z + a.x * w + a.w * x - a.z * y;
        out.y = a.w * y - a.x * z + a.z * x + a.y * w;
        out.z = a.x * y + a.w * z - a.y * x + a.z * w;
    }


};

extern "C" GameQuat __cdecl QuatConjugate(const GameQuat& q);

extern "C" void __cdecl TransformAABB(const GameMat3* pMat, const GameVec3* pMin, const GameVec3* pMax, GameVec3* pOutMin, GameVec3* pOutMax);

__forceinline GameVec3 RotateByQuat(const GameQuat& q, const GameVec3& v) {
    if (q.w == 1.0f || q.w == -1.0f) {
        return v;
    }
    float fXX = q.x * q.x;
    float fYY = q.y * q.y;
    float fZZ = q.z * q.z;
    float fXY = q.y * q.x;
    float fXZ = q.z * q.x;
    float fWX = q.x * q.w;
    float fYZ = q.z * q.y;
    float fWY = q.y * q.w;
    float fWZ = q.z * q.w;

    return GameVec3(
        v.x + 2.0f * (-(fYY + fZZ) * v.x + (fXY - fWZ) * v.y + (fWY + fXZ) * v.z),
        v.y + 2.0f * ((fYZ - fWX) * v.z - (fXX + fZZ) * v.y + (fXY + fWZ) * v.x),
        v.z + 2.0f * ((fYZ + fWX) * v.y - (fXX + fYY) * v.z + (fXZ - fWY) * v.x)
    );
}

struct CCamera {
    unsigned int m_pad00[31];
    GameVec3 m_vWorldPos;
    GameQuat m_qWorldRot;
};

class CInnerRenderable {
public:
    virtual void VFunc(int);
    void* m_vtablePad[153];
};

// Build exact vtable offset 0x268 (slot 154)
class CInnerSubTarget {
public:
    virtual void V000() = 0; virtual void V004() = 0; virtual void V008() = 0; virtual void V00c() = 0;
    virtual void V010() = 0; virtual void V014() = 0; virtual void V018() = 0; virtual void V01c() = 0;
    virtual void V020() = 0; virtual void V024() = 0; virtual void V028() = 0; virtual void V02c() = 0;
    virtual void V030() = 0; virtual void V034() = 0; virtual void V038() = 0; virtual void V03c() = 0;
    virtual void V040() = 0; virtual void V044() = 0; virtual void V048() = 0; virtual void V04c() = 0;
    virtual void V050() = 0; virtual void V054() = 0; virtual void V058() = 0; virtual void V05c() = 0;
    virtual void V060() = 0; virtual void V064() = 0; virtual void V068() = 0; virtual void V06c() = 0;
    virtual void V070() = 0; virtual void V074() = 0; virtual void V078() = 0; virtual void V07c() = 0;
    virtual void V080() = 0; virtual void V084() = 0; virtual void V088() = 0; virtual void V08c() = 0;
    virtual void V090() = 0; virtual void V094() = 0; virtual void V098() = 0; virtual void V09c() = 0;
    virtual void V0a0() = 0; virtual void V0a4() = 0; virtual void V0a8() = 0; virtual void V0ac() = 0;
    virtual void V0b0() = 0; virtual void V0b4() = 0; virtual void V0b8() = 0; virtual void V0bc() = 0;
    virtual void V0c0() = 0; virtual void V0c4() = 0; virtual void V0c8() = 0; virtual void V0cc() = 0;
    virtual void V0d0() = 0; virtual void V0d4() = 0; virtual void V0d8() = 0; virtual void V0dc() = 0;
    virtual void V0e0() = 0; virtual void V0e4() = 0; virtual void V0e8() = 0; virtual void V0ec() = 0;
    virtual void V0f0() = 0; virtual void V0f4() = 0; virtual void V0f8() = 0; virtual void V0fc() = 0;
    virtual void V100() = 0; virtual void V104() = 0; virtual void V108() = 0; virtual void V10c() = 0;
    virtual void V110() = 0; virtual void V114() = 0; virtual void V118() = 0; virtual void V11c() = 0;
    virtual void V120() = 0; virtual void V124() = 0; virtual void V128() = 0; virtual void V12c() = 0;
    virtual void V130() = 0; virtual void V134() = 0; virtual void V138() = 0; virtual void V13c() = 0;
    virtual void V140() = 0; virtual void V144() = 0; virtual void V148() = 0; virtual void V14c() = 0;
    virtual void V150() = 0; virtual void V154() = 0; virtual void V158() = 0; virtual void V15c() = 0;
    virtual void V160() = 0; virtual void V164() = 0; virtual void V168() = 0; virtual void V16c() = 0;
    virtual void V170() = 0; virtual void V174() = 0; virtual void V178() = 0; virtual void V17c() = 0;
    virtual void V180() = 0; virtual void V184() = 0; virtual void V188() = 0; virtual void V18c() = 0;
    virtual void V190() = 0; virtual void V194() = 0; virtual void V198() = 0; virtual void V19c() = 0;
    virtual void V1a0() = 0; virtual void V1a4() = 0; virtual void V1a8() = 0; virtual void V1ac() = 0;
    virtual void V1b0() = 0; virtual void V1b4() = 0; virtual void V1b8() = 0; virtual void V1bc() = 0;
    virtual void V1c0() = 0; virtual void V1c4() = 0; virtual void V1c8() = 0; virtual void V1cc() = 0;
    virtual void V1d0() = 0; virtual void V1d4() = 0; virtual void V1d8() = 0; virtual void V1dc() = 0;
    virtual void V1e0() = 0; virtual void V1e4() = 0; virtual void V1e8() = 0; virtual void V1ec() = 0;
    virtual void V1f0() = 0; virtual void V1f4() = 0; virtual void V1f8() = 0; virtual void V1fc() = 0;
    virtual void V200() = 0; virtual void V204() = 0; virtual void V208() = 0; virtual void V20c() = 0;
    virtual void V210() = 0; virtual void V214() = 0; virtual void V218() = 0; virtual void V21c() = 0;
    virtual void V220() = 0; virtual void V224() = 0; virtual void V228() = 0; virtual void V22c() = 0;
    virtual void V230() = 0; virtual void V234() = 0; virtual void V238() = 0; virtual void V23c() = 0;
    virtual void V240() = 0; virtual void V244() = 0; virtual void V248() = 0; virtual void V24c() = 0;
    virtual void V250() = 0; virtual void V254() = 0; virtual void V258() = 0; virtual void V25c() = 0;
    virtual void V260() = 0; virtual void V264() = 0;
    virtual void UpdateForCamera(CCamera* pCamera) = 0;
};

struct CSubHolder {
    unsigned int m_pad00[5];
    CInnerSubTarget* m_pInner;
    CInnerSubTarget* GetInner() const { return m_pInner; }
};

class CSubNode {
public:
    virtual void V00() = 0;
    virtual void V04() = 0;
    virtual void V08() = 0;
    virtual void V0c() = 0;
    virtual void V10() = 0;
    virtual CSubHolder* GetSubHolder() = 0;
};

class CMeshRenderNode {
public:
    unsigned int m_pad00[6];
    float m_fCameraDepth;
    unsigned int m_pad1c[23];
    GameVec3 m_vWorldPos;
    GameQuat m_qWorldRot;
    unsigned int m_pad94[79];
    GameVec3 m_vBoundsMin;
    GameVec3 m_vBoundsMax;
    unsigned int m_pad1e8[9];
    CSubNode* m_pSubNode;

    void ComputeCameraDepth(CCamera* pCamera);
};

void CMeshRenderNode::ComputeCameraDepth(CCamera* pCamera) {
    GameVec3 vBoxMin;
    GameVec3 vBoxMax;

    GameMat3 mRot;
    {
        GameQuat qRel;
        m_qWorldRot.MulLeft(QuatConjugate(pCamera->m_qWorldRot), qRel);
        qRel.ToMatrix3x3(&mRot);
    }

    TransformAABB(&mRot, &m_vBoundsMin, &m_vBoundsMax, &vBoxMin, &vBoxMax);

    GameVec3 vRelPos = m_vWorldPos - pCamera->m_vWorldPos;
    vRelPos = RotateByQuat(QuatConjugate(pCamera->m_qWorldRot), vRelPos);

    vBoxMin += vRelPos;
    vBoxMax += vRelPos;

    if ((vBoxMin.z < 0.0f && vBoxMax.z > 0.0f) || (vBoxMin.z > 0.0f && vBoxMax.z < 0.0f)) {
        m_fCameraDepth = 0.0f;
    } else {
        float fAbsMin = (float)fabs(vBoxMin.z);
        float fAbsMax = (float)fabs(vBoxMax.z);
        m_fCameraDepth = (fAbsMin < fAbsMax) ? fAbsMin : fAbsMax;
    }

    if (m_pSubNode != NULL && m_pSubNode->GetSubHolder() != NULL) {
        m_pSubNode->GetSubHolder()->GetInner()->UpdateForCamera(pCamera);
    }
}
