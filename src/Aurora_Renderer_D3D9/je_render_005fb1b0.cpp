// Function: je_render_005fb1b0
// Address:  0x005fb1b0 (147 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:17:09.430Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005fb1b0
/*
 * Notes:
 * CAuroraModel::RenderModel (0x005fb1b0, 147 bytes) pushes the Aurora matrix stack, applies the model's current position, orientation, and optional uniform scale, renders the model's node hierarchy, snapshots the transform into the previous-frame fields, and pops the matrix stack.
 * 
 * Parameters & Key Fields:
 * - this (CAuroraModel*): Model instance with:
 *   - m_pRootNode (+0x6c): Root CAuroraNode* whose virtual slot +0x74 (HasActiveRenderState) controls the boolean flag passed to RenderHierarchy.
 *   - m_vPos (+0x78, Vector3) and m_qRot (+0x84, Quat): Current world/local position and orientation.
 *   - m_vPrevPos (+0x94, Vector3) and m_qPrevRot (+0xa0, Quat): Previous-frame transform snapshot updated after rendering.
 *   - m_fScale (+0x238, float): Uniform model scale factor.
 * 
 * Algorithm & Side Effects:
 * 1. Calls PushMatrixStack() (0x005c8f20) and MultiplyMatrixPosRot(&m_vPos, &m_qRot) (0x005c7df0).
 * 2. Performs an integer bit-pattern comparison of m_fScale against 1.0f (0x3f800000); if not equal, applies uniform scaling via ScaleMatrixStack(m_fScale, m_fScale, m_fScale) (0x005c79b0).
 * 3. Queries m_pRootNode->HasActiveRenderState() != 0 and invokes RenderHierarchy(m_pRootNode, 1, bState) (0x005fa140).
 * 4. Copies m_vPos into m_vPrevPos and m_qRot into m_qPrevRot.
 * 5. Tail-calls PopMatrixStack() (0x005cbb20).
 * 
 * Compiler & Codegen Notes:
 * - ebx and edi cache &m_vPos and &m_qRot across the entire function for both MultiplyMatrixPosRot and the post-render struct copies.
 * - The final PopMatrixStack() is emitted as a sibcall jmp after restoring edi, esi, and ebx.
 */

#include "je_common.h"

struct Quat {
    float x, y, z, w;
};

extern void __cdecl PushMatrixStack();
extern void __cdecl MultiplyMatrixPosRot(Vector3* pPos, Quat* pRot);
extern void __cdecl ScaleMatrixStack(float fX, float fY, float fZ);
extern void __cdecl PopMatrixStack();

class CAuroraNode {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70();
    virtual int HasActiveRenderState();
};

class CAuroraModel {
public:
    unsigned char m_pad00[0x6C];
    CAuroraNode* m_pRootNode;
    unsigned char m_pad70[0x08];
    Vector3 m_vPos;
    Quat m_qRot;
    Vector3 m_vPrevPos;
    Quat m_qPrevRot;
    unsigned char m_padB0[0x188];
    float m_fScale;

    void RenderHierarchy(CAuroraNode* pNode, int nPass, bool bState);
    void RenderModel();
};

void CAuroraModel::RenderModel() {
    PushMatrixStack();
    MultiplyMatrixPosRot(&m_vPos, &m_qRot);
    if (*(int*)&m_fScale != 0x3f800000) {
        ScaleMatrixStack(m_fScale, m_fScale, m_fScale);
    }
    RenderHierarchy(m_pRootNode, 1, m_pRootNode->HasActiveRenderState() != 0);
    m_vPrevPos = m_vPos;
    m_qPrevRot = m_qRot;
    PopMatrixStack();
}
