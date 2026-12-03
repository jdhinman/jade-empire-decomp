// Function: je_render_0059e170
// Address:  0x0059e170 (1277 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:45:09.179Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059e170
/*
 * Notes:
 * Computes the world-space position (outPos) and orientation quaternion (outQuat) of an Aurora engine scene-graph node (AurNode) in Aurora_Renderer_D3D9.cpp. Calling convention is __thiscall (ecx=this, two output references AurVec3& outPos and AurQuat& outQuat, callee cleanup ret 0x8, 0x3c-byte local frame).
 * 
 * Struct offsets:
 * - AurNode: +0x04 m_pNodeData (AurNodeData* with flags bitmask at +0x00), +0x08 m_vPosition (AurVec3: x,y,z), +0x14 m_qOrientation (AurQuat in w,x,y,z order), +0x24 m_fScale (float), +0x34 m_pParent (AurNode*), +0x38 m_pModel (AurModel*).
 * - AurModel: +0x78 m_vPosition (AurVec3), +0x84 m_qOrientation (AurQuat), +0x238 m_fScale (float).
 * 
 * Algorithm & edge cases:
 * - Initializes outPos to (0,0,0) and outQuat to identity (1,0,0,0). If m_pModel is null, immediately copies the node local m_vPosition and m_qOrientation and returns without applying scale or traversing parents.
 * - Otherwise walks up the parent chain via while (pNode != 0), issuing _mm_prefetch(&pNode->m_pParent->m_vPosition, _MM_HINT_T0) (a non-faulting hint even when m_pParent is null at the root) and skipping any node whose m_pNodeData->m_nFlags has both bits 0x1001 set.
 * - For each active node and finally for m_pModel, scales outPos by m_fScale, applies quaternion rotation (bypassing the 2*(...) rotation math when qw == 1.0f || qw == -1.0f), translates by m_vPosition, and left-multiplies outQuat by m_qOrientation.
 * 
 * Codegen notes: Under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR-), using while (pNode != 0) instead of do-while lets the optimizer elide the entry null check on this while matching the exact loop-inversion and commutative x87 fld/fmul operand canonicalization across both the parent loop and final model transform.
 */

#include "je_common.h"
#include <xmmintrin.h>

struct AurVec3 {
    float x, y, z;
    AurVec3() : x(0.0f), y(0.0f), z(0.0f) {}
    AurVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct AurQuat {
    float w, x, y, z;
    AurQuat() : w(1.0f), x(0.0f), y(0.0f), z(0.0f) {}
    AurQuat(float fw, float fx, float fy, float fz) : w(fw), x(fx), y(fy), z(fz) {}
};

struct AurNodeData {
    uint32_t m_nFlags;
};

struct AurModel {
    uint8_t m_pad00[0x78];
    AurVec3 m_vPosition;
    AurQuat m_qOrientation;
    uint8_t m_pad94[0x1a4];
    float m_fScale;
};

struct AurNode {
    uint32_t m_nField00;
    AurNodeData *m_pNodeData;
    AurVec3 m_vPosition;
    AurQuat m_qOrientation;
    float m_fScale;
    uint32_t m_pad28[3];
    AurNode *m_pParent;
    AurModel *m_pModel;

    void sub_0059e170(AurVec3 &outPos, AurQuat &outQuat);
};

void AurNode::sub_0059e170(AurVec3 &outPos, AurQuat &outQuat) {
    outPos = AurVec3(0.0f, 0.0f, 0.0f);
    outQuat = AurQuat(1.0f, 0.0f, 0.0f, 0.0f);
    AurModel *pModel = m_pModel;
    if (pModel == 0) {
        outPos = m_vPosition;
        outQuat = m_qOrientation;
        return;
    }
    float qw, qx, qy, qz;
    float sx, sy, sz;
    float px, py, pz;
    float rw, rx, ry, rz;
    AurNode *pNode = this;
    while (pNode != 0) {
        _mm_prefetch((const char *)&pNode->m_pParent->m_vPosition, _MM_HINT_T0);
        if ((pNode->m_pNodeData->m_nFlags & 0x1001) != 0x1001) {
            qw = pNode->m_qOrientation.w;
            qx = pNode->m_qOrientation.x;
            qy = pNode->m_qOrientation.y;
            qz = pNode->m_qOrientation.z;
            sx = pNode->m_fScale * outPos.x;
            sy = pNode->m_fScale * outPos.y;
            sz = pNode->m_fScale * outPos.z;
            px = pNode->m_vPosition.x;
            py = pNode->m_vPosition.y;
            pz = pNode->m_vPosition.z;
            if (qw != 1.0f && qw != -1.0f) {
                outPos.x = 2.0f * (-(qy * qy + qz * qz) * sx + (qy * qx - qz * qw) * sy + (qy * qw + qz * qx) * sz) + px + sx;
                outPos.y = 2.0f * ((qz * qw + qy * qx) * sx - (qx * qx + qz * qz) * sy + (qz * qy - qx * qw) * sz) + py + sy;
                outPos.z = 2.0f * ((qz * qx - qy * qw) * sx + (qx * qw + qz * qy) * sy - (qx * qx + qy * qy) * sz) + pz + sz;
            } else {
                outPos.x = px + sx;
                outPos.y = py + sy;
                outPos.z = pz + sz;
            }
            rw = outQuat.w;
            rx = outQuat.x;
            ry = outQuat.y;
            rz = outQuat.z;
            outQuat.w = rw * qw - rx * qx - ry * qy - rz * qz;
            outQuat.x = qy * rz + rw * qx + rx * qw - ry * qz;
            outQuat.y = ry * qw - rz * qx + rx * qz + rw * qy;
            outQuat.z = ry * qx + rz * qw - rx * qy + rw * qz;
        }
        pNode = pNode->m_pParent;
    }

    qw = pModel->m_qOrientation.w;
    qx = pModel->m_qOrientation.x;
    qy = pModel->m_qOrientation.y;
    qz = pModel->m_qOrientation.z;
    sx = outPos.x * pModel->m_fScale;
    sy = pModel->m_fScale * outPos.y;
    sz = pModel->m_fScale * outPos.z;
    px = pModel->m_vPosition.x;
    py = pModel->m_vPosition.y;
    pz = pModel->m_vPosition.z;
    if (qw != 1.0f && qw != -1.0f) {
        outPos.x = 2.0f * (-(qy * qy + qz * qz) * sx + (qy * qx - qz * qw) * sy + (qy * qw + qz * qx) * sz) + px + sx;
        outPos.y = 2.0f * ((qz * qw + qy * qx) * sx - (qx * qx + qz * qz) * sy + (qz * qy - qx * qw) * sz) + py + sy;
        outPos.z = 2.0f * ((qz * qx - qy * qw) * sx + (qx * qw + qz * qy) * sy - (qx * qx + qy * qy) * sz) + pz + sz;
    } else {
        outPos.x = px + sx;
        outPos.y = py + sy;
        outPos.z = pz + sz;
    }
    rw = outQuat.w;
    rx = outQuat.x;
    ry = outQuat.y;
    rz = outQuat.z;
    outQuat.w = rw * qw - rx * qx - ry * qy - rz * qz;
    outQuat.x = qy * rz + rw * qx + rx * qw - ry * qz;
    outQuat.y = ry * qw - rz * qx + rx * qz + rw * qy;
    outQuat.z = ry * qx + rz * qw - rx * qy + rw * qz;
}
