// Function: je_render_0060cc70
// Address:  0x0060cc70 (875 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:27:03.191Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060cc70
/*
 * Notes:
 * CAnimRootMotionBlender::BlendAndSyncRoot runs an animation blend step on a physics/model node and, when root-motion synchronization is enabled on the node's model flags, transfers the resulting local position and orientation delta onto the parent transform node.
 * 
 * Classes & Parameters (__thiscall):
 * - CPhysicsNode: vtable slot +0x74 GetModelFlags() returning CModelFlags* (byte m_bSyncRootMotion at +0x50); GameVec3 m_vPos at +0x08; GameQuat m_qRot at +0x14; CTransformNode* m_pParent at +0x38.
 * - CTransformNode: vtable slot +0x9c SetPosition(GameVec3) returning GameVec3 by value; vtable slot +0xa0 SetOrientation(GameQuat) returning GameQuat by value; GameVec3 m_vWorldPos at +0x78; GameQuat m_qWorldRot at +0x84.
 * - Parameters: pNode (CPhysicsNode*), nUnused (int, unused in this override), and three forwarded blend arguments (nArg2, nArg3, nArg4) passed to ApplyBlendStep.
 * 
 * Algorithm & Side Effects:
 * 1. Snapshots pre-blend pose: qOldRot = pNode->m_qRot, vOldPos = pNode->m_vPos, and vOldParentPos = pNode->m_pParent->m_vWorldPos.
 * 2. Invokes this->ApplyBlendStep(pNode, nArg2, nArg3, nArg4) to update the node's animated local transform.
 * 3. Queries pNode->GetModelFlags()->m_bSyncRootMotion; if zero, exits immediately without modifying the parent transform.
 * 4. Otherwise resets the parent's position to (0, 0, 0) via SetPosition, computes the incremental orientation delta (pNode->m_qRot * QuatConjugate(qOldRot)) * pNode->m_pParent->m_qWorldRot and applies it via SetOrientation, rotates the local translation delta (pNode->m_vPos - vOldPos) into world space using the updated m_pParent->m_qWorldRot (fast-pathing identity w == +/-1.0f), and sets the parent's final position to vOldParentPos + vDelta.
 * 
 * Compiler Codegen Details (MSVC 7.1 /O2):
 * - Exact 0x58-byte stack frame with ebx/ebp/esi/edi saved and ret 0x14.
 * - Free __forceinline operator*(const GameQuat&, const GameQuat&) aligns operand evaluation order in both chained quaternion multiplications (including reusing the 8-byte cdecl stack args of QuatConjugate via sub esp, 0x8 before SetOrientation), and RotateByQuat with integer-level 0x3f800000/0xbf800000 identity comparisons matches all 294 instructions (875 bytes).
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

struct GameQuat {
    float w;
    float x;
    float y;
    float z;

    GameQuat() {}
    GameQuat(float fw, float fx, float fy, float fz) : w(fw), x(fx), y(fy), z(fz) {}

};

__forceinline GameQuat operator*(const GameQuat& a, const GameQuat& b) {
    return GameQuat(
        a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z,
        a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
        a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
        a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w
    );
}

extern "C" GameQuat __cdecl QuatConjugate(const GameQuat& q);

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

struct CModelFlags {
    unsigned int m_pad00[20];
    unsigned char m_bSyncRootMotion;
};

class CTransformNode {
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
    virtual void VFunc5c() = 0;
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
    virtual GameVec3 SetPosition(GameVec3 vPos) = 0;
    virtual GameQuat SetOrientation(GameQuat qRot) = 0;

    unsigned int m_pad04[29];
    GameVec3 m_vWorldPos;
    GameQuat m_qWorldRot;
};

class CPhysicsNode {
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
    virtual void VFunc5c() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6c() = 0;
    virtual void VFunc70() = 0;
    virtual CModelFlags* GetModelFlags() = 0;

    unsigned int m_pad04;
    GameVec3 m_vPos;
    GameQuat m_qRot;
    unsigned int m_pad24[5];
    CTransformNode* m_pParent;
};

class CAnimRootMotionBlender {
public:
    void ApplyBlendStep(CPhysicsNode* pNode, int nArg2, int nArg3, int nArg4);
    void BlendAndSyncRoot(CPhysicsNode* pNode, int nUnused, int nArg2, int nArg3, int nArg4);
};

void CAnimRootMotionBlender::BlendAndSyncRoot(CPhysicsNode* pNode, int nUnused, int nArg2, int nArg3, int nArg4) {
    GameQuat qOldRot = pNode->m_qRot;
    GameVec3 vOldPos = pNode->m_vPos;
    GameVec3 vOldParentPos = pNode->m_pParent->m_vWorldPos;

    ApplyBlendStep(pNode, nArg2, nArg3, nArg4);

    if (pNode->GetModelFlags()->m_bSyncRootMotion != 0) {
        pNode->m_pParent->SetPosition(GameVec3(0.0f, 0.0f, 0.0f));
        pNode->m_pParent->SetOrientation((pNode->m_qRot * QuatConjugate(qOldRot)) * pNode->m_pParent->m_qWorldRot);
        GameVec3 vDelta = RotateByQuat(pNode->m_pParent->m_qWorldRot, pNode->m_vPos - vOldPos);
        pNode->m_pParent->SetPosition(vOldParentPos + vDelta);
    }
}
