// Function: je_render_005ddae0
// Address:  0x005ddae0 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:21:36.329Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ddae0
/*
 * Notes:
 * Role & Subsystem:
 * Scene-node transform synchronization method (CAurNodeTransformController::ApplyTransform) in Aurora_Renderer_D3D9.cpp. Pulls updated position and orientation from an attached transform source directly into a target Aurora scene node and notifies the node to refresh its derived transform state.
 * 
 * Parameters & Struct Layout:
 * - Calling convention: __thiscall (this in ECX, 0 stack arguments, plain ret).
 * - Controller layout: m_pTargetNode (CAurSceneNode*) at offset +0x10; m_pTransformSource (CAurTransformSource*) at offset +0x18.
 * - Target scene node (CAurSceneNode): m_vPosition (Vector3, 12 bytes) at offset +0x78; m_qOrientation (Quaternion) at offset +0x84; virtual notification method NotifyTransformChanged(int32_t, int32_t) at vtable offset +0x230 (slot 140).
 * - Transform source (CAurTransformSource): virtual GetTransform(Vector3*, Quaternion*) at vtable offset +0x0C (slot 3).
 * 
 * Algorithm & Edge Cases:
 * Assumes both m_pTargetNode and m_pTransformSource are non-null (no null checks). Calls m_pTransformSource->GetTransform(&pNode->m_vPosition, &pNode->m_qOrientation) to write the new local transform in place, then invokes pNode->NotifyTransformChanged(0, 0).
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2) caches m_pTargetNode in ESI across the first virtual call, overwrites ECX with m_pTransformSource, pushes `&pNode->m_qOrientation` ([esi+0x84]) then `&pNode->m_vPosition` ([esi+0x78]) right-to-left via EDX, dispatches `[eax+0xC]`, reloads the node vtable from `[esi]`, pushes (0, 0), restores `mov ecx, esi`, and dispatches `[eax+0x230]`.
 */

#include "je_common.h"

#define VSLOT_4(p) \
    virtual void VSlot_##p##_0() = 0; \
    virtual void VSlot_##p##_1() = 0; \
    virtual void VSlot_##p##_2() = 0; \
    virtual void VSlot_##p##_3() = 0;

#define VSLOT_16(p) \
    VSLOT_4(p##_0) \
    VSLOT_4(p##_1) \
    VSLOT_4(p##_2) \
    VSLOT_4(p##_3)

class CAurTransformSource {
public:
    virtual void Release() = 0;
    virtual void Reset() = 0;
    virtual void Update() = 0;
    virtual void GetTransform(Vector3* pOutPosition, Quaternion* pOutOrientation) = 0;
};

class CAurSceneNode {
public:
    VSLOT_16(A)
    VSLOT_16(B)
    VSLOT_16(C)
    VSLOT_16(D)
    VSLOT_16(E)
    VSLOT_16(F)
    VSLOT_16(G)
    VSLOT_16(H)
    VSLOT_4(I0)
    VSLOT_4(I1)
    VSLOT_4(I2)
    virtual void NotifyTransformChanged(int32_t nFlags, int32_t nReserved) = 0;

    uint8_t m_pad04[0x74];
    Vector3 m_vPosition;
    Quaternion m_qOrientation;
};

class CAurNodeTransformController {
public:
    uint8_t m_pad00[0x10];
    CAurSceneNode* m_pTargetNode;
    uint8_t m_pad14[0x04];
    CAurTransformSource* m_pTransformSource;

    void ApplyTransform();
};

void CAurNodeTransformController::ApplyTransform() {
    CAurSceneNode* pNode = this->m_pTargetNode;
    this->m_pTransformSource->GetTransform(&pNode->m_vPosition, &pNode->m_qOrientation);
    pNode->NotifyTransformChanged(0, 0);
}
