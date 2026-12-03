// Function: je_render_0063cc20
// Address:  0x0063cc20 (535 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:52:54.282Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063cc20
/*
 * Notes:
 * Purpose: CAuroraEmitterNode::sub_0063cc20 (Aurora_Renderer_D3D9.cpp) updates and dispatches rendering for an Aurora particle emitter node. It first checks the render-state visibility flag (CRenderState+0x1e4 bit 0) against the emitter active flag (this+0x22c) and returns early if hidden/inactive. When chunk/mesh particle mode is enabled (CRenderState+0xdc != 0), it iterates over active particle items (this+0x1c0 array, this+0x1c4 count), skipping entries without a scene node (item+0x70). For each valid item, it calls CSceneNode::SetPosition (vtable+0x9c) with item+0x08 (Vector3) and, when emitter rotation rate (this+0xcc) is non-zero and item orientation lock (item+0x68) is clear, constructs an axis-angle quaternion via je_render_005c3010 from item+0x44 (Vector3 axis) and item+0x20 (float angle), left-multiplies it with item+0x34 (w,x,y,z Quaternion), and passes the result to CSceneNode::SetOrientation (vtable+0xa0). When chunk mode is disabled, it dispatches on render type (this+0x130): type 3 fetches a sub-emitter group via vtable+0xcc, aborts if this+0x22c is zero when a group exists, renders each child emitter in group+0x290 (count at group+0x2a8) via je_render_0063b010, and then renders this emitter via je_render_0063b010; type 6 calls je_render_0063bc10; all other types call je_render_0063a860. ABI/Codegen & Edge Cases: Uses __thiscall with 0x40-byte frame (4B loop counter, 12B SetPosition sret, 16B multiply temp, 16B axis-angle temp, 16B SetOrientation sret). Free __forceinline operator*(const CQuat&, const CQuat&) inlines the Hamilton product in exact x87 fld/fmul order with zero SEH overhead. Edge cases include non-positive particle or child counts (<= 0), null scene node pointers, null sub-emitter group (falls through to self-render without checking this+0x22c), and zero rotation rate (0.0f comparison via fucompp/fnstsw/test ah,0x44/jnp).
 */

#include "je_common.h"

struct CQuat {
    float w;
    float x;
    float y;
    float z;

    CQuat() {}
    CQuat(Vector3 axis, float angle);
};

__forceinline CQuat operator*(const CQuat& a, const CQuat& b) {
    CQuat res;
    res.w = a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z;
    res.x = a.y * b.z + a.x * b.w + a.w * b.x - a.z * b.y;
    res.y = a.w * b.y - a.x * b.z + a.z * b.x + a.y * b.w;
    res.z = a.x * b.y + a.w * b.z - a.y * b.x + a.z * b.w;
    return res;
}

class CSceneNode {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual void VFunc29() {}
    virtual void VFunc30() {}
    virtual void VFunc31() {}
    virtual void VFunc32() {}
    virtual void VFunc33() {}
    virtual void VFunc34() {}
    virtual void VFunc35() {}
    virtual void VFunc36() {}
    virtual void VFunc37() {}
    virtual void VFunc38() {}
    virtual Vector3 SetPosition(Vector3 pos);
    virtual CQuat SetOrientation(CQuat orient);
};

struct CParticleItem {
    uint8_t pad_00[0x08];
    Vector3 m_vPosition;
    uint8_t pad_14[0x0c];
    float m_fAngle;
    uint8_t pad_24[0x10];
    CQuat m_qOrientation;
    Vector3 m_vAxis;
    uint8_t pad_50[0x18];
    uint8_t m_bSkipOrient;
    uint8_t pad_69[0x07];
    CSceneNode* m_pNode;
};

struct CRenderState {
    uint8_t pad_00[0xdc];
    uint8_t m_bUseChunks;
    uint8_t pad_dd[0x107];
    uint8_t m_nFlags;
};

class CAuroraEmitterNode;

struct CSubEmitterGroup {
    uint8_t pad_00[0x290];
    CAuroraEmitterNode** m_pNodes;
    uint8_t pad_294[0x14];
    int32_t m_nNodeCount;
};

class CAuroraEmitterNode {
public:
    CRenderState* m_pState;
    uint8_t pad_08[0xc4];
    float m_fRotationRate;
    uint8_t pad_d0[0x60];
    int32_t m_nRenderType;
    uint8_t pad_134[0x8c];
    CParticleItem** m_pItems;
    int32_t m_nItemCount;
    uint8_t pad_1c8[0x64];
    int32_t m_nActiveFlag;

    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual void VFunc29() {}
    virtual void VFunc30() {}
    virtual void VFunc31() {}
    virtual void VFunc32() {}
    virtual void VFunc33() {}
    virtual void VFunc34() {}
    virtual void VFunc35() {}
    virtual void VFunc36() {}
    virtual void VFunc37() {}
    virtual void VFunc38() {}
    virtual void VFunc39() {}
    virtual void VFunc40() {}
    virtual void VFunc41() {}
    virtual void VFunc42() {}
    virtual void VFunc43() {}
    virtual void VFunc44() {}
    virtual void VFunc45() {}
    virtual void VFunc46() {}
    virtual void VFunc47() {}
    virtual void VFunc48() {}
    virtual void VFunc49() {}
    virtual void VFunc50() {}
    virtual CSubEmitterGroup* GetSubGroup();

    void RenderBillboardList();
    void RenderRibbonList();
    void RenderDefaultList();
    void sub_0063cc20();
};

void CAuroraEmitterNode::sub_0063cc20() {
    CRenderState* pState = m_pState;
    if ((pState->m_nFlags & 1) && !m_nActiveFlag) {
        return;
    }
    if (pState->m_bUseChunks) {
        for (int i = 0; i < m_nItemCount; i++) {
            CParticleItem* pItem = m_pItems[i];
            if (pItem->m_pNode) {
                pItem->m_pNode->SetPosition(pItem->m_vPosition);
                if (m_fRotationRate != 0.0f && !pItem->m_bSkipOrient) {
                    pItem->m_pNode->SetOrientation(CQuat(pItem->m_vAxis, pItem->m_fAngle) * pItem->m_qOrientation);
                }
            }
        }
    } else {
        if (m_nRenderType == 3) {
            CSubEmitterGroup* pGroup = GetSubGroup();
            if (pGroup) {
                if (!m_nActiveFlag) {
                    return;
                }
                for (int i = 0; i < pGroup->m_nNodeCount; i++) {
                    pGroup->m_pNodes[i]->RenderBillboardList();
                }
            }
            RenderBillboardList();
        } else if (m_nRenderType == 6) {
            RenderRibbonList();
        } else {
            RenderDefaultList();
        }
    }
}
