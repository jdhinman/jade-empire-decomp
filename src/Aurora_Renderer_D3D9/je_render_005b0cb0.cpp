// Function: je_render_005b0cb0
// Address:  0x005b0cb0 (242 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:26:22.394Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b0cb0
/*
 * Notes:
 * CAuroraRenderNode::SyncWorldTransform (VA 0x005b0cb0, Aurora_Renderer_D3D9.cpp) synchronizes a renderer scene node's world position and orientation from its attached transform provider, or resets them to the identity transform when no provider is bound.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CAuroraRenderNode instance (no stack arguments).
 * - +0x34 (ITransformProvider* m_pTransformProvider): optional source interface; vtable +0x0C GetWorldTransform(CVector3*, CQuaternion*).
 * - Local stack frame (0x2C bytes): CVector3 vPos at [esp+0x04..0x0C], shared temporary CVector3/CQuaternion at [esp+0x10..0x1F], and CQuaternion qRot (w, x, y, z) at [esp+0x20..0x2C].
 * 
 * Algorithm & Side Effects:
 * 1. Default-constructs vPos to (0, 0, 0) and qRot to identity (w=1.0f, x=0, y=0, z=0).
 * 2. If m_pTransformProvider is non-null, queries m_pTransformProvider->GetWorldTransform(&vPos, &qRot) via vtable +0x0C.
 * 3. Otherwise assigns vPos = CVector3(0.0f, 0.0f, 0.0f) and qRot = CQuaternion(1.0f, 0.0f, 0.0f, 0.0f).
 * 4. Applies the resulting transform via SetWorldTransform(&vPos, &qRot) (0x005a9bf0).
 * 
 * Compiler Codegen Notes:
 * Placing a single shared SetWorldTransform(&vPos, &qRot) call after the if/else causes MSVC 7.1 (/O2 /G7) to tail-duplicate the call and epilogue into both branches while preserving the exact ECX/EDX/EAX register phase across the temporary-to-local copy sequence.
 */

#include "je_common.h"

struct CVector3 {
    float x, y, z;

    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CQuaternion {
    float w, x, y, z;

    CQuaternion() {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
        w = 1.0f;
    }

    CQuaternion(float fw, float fx, float fy, float fz) : w(fw), x(fx), y(fy), z(fz) {}
};

class ITransformProvider {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void GetWorldTransform(CVector3* pPos, CQuaternion* pRot);
};

class CAuroraRenderNode {
public:
    uint8_t m_pad00[0x34];
    ITransformProvider* m_pTransformProvider;

    void SetWorldTransform(const CVector3* pPos, const CQuaternion* pRot);
    void SyncWorldTransform();
};

void CAuroraRenderNode::SyncWorldTransform() {
    CVector3 vPos;
    CQuaternion qRot;

    if (m_pTransformProvider) {
        m_pTransformProvider->GetWorldTransform(&vPos, &qRot);
    } else {
        vPos = CVector3(0.0f, 0.0f, 0.0f);
        qRot = CQuaternion(1.0f, 0.0f, 0.0f, 0.0f);
    }
    SetWorldTransform(&vPos, &qRot);
}
