// Function: je_render_00604fa0
// Address:  0x00604fa0 (1459 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:09:59.553Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00604fa0
/*
 * Notes:
 * CDanglyMeshNode::SatisfyConstraints (thiscall, void) solves anchor and Jakobsen Verlet distance constraints for a cloth/hair dangly mesh node.
 * 
 * Algorithm and Struct Layout:
 * First, it updates all m_nNumAnchors (+0x90) pinned anchor vertices from the m_pAnchors (+0x8c, 0x14-byte CAnchorConstraint) array: for each anchor, it calls virtual GetWorldTransform (vtable +0x0c) on m_pBoneNode (+0x10) and writes qBoneRot.Rotate(m_vLocalOffset) + vBonePos into m_pVertPositions[m_nVertIdx] (this+0x80).
 * 
 * Next, it computes an adaptive solver iteration multiplier from the first pin constraint in m_pMeshData (+0x04)->m_pPinConstraints (+0x148, count at +0x14c, 0x0c-byte {m_nVert0, m_nVert1, m_fRestLength}): it measures stretch ratio |len - rest| / rest, takes log2(fStretch) + 1.0f clamped to [1.0f, 4.0f], resets to 1.0f if g_fFrameDeltaTime > 0.04f, and multiplies by m_pMeshData->m_nIterations (+0x16c) (scaled by m_pModel->m_pGravityInfo->m_fIterScale at +0x44 when present).
 * 
 * For each relaxation iteration, it runs two Jakobsen square-root-approximation passes:
 * 1. Pin constraints (m_pPinConstraints): pushes the movable endpoint m_nVert1 by (vDelta * 2.0f) * (rest^2 / (dot(vDelta, vDelta) + rest^2) - 0.5f) via GameVec3::operator-=.
 * 2. Free constraints (m_pFreeConstraints at +0x130, count +0x134): splits the half-correction across both endpoints (m_nVert0 -= vDelta, m_nVert1 += vDelta).
 * 
 * Compiler Codegen Notes:
 * Inlining pC->m_fRestLength * pC->m_fRestLength inside the pin constraint expression evaluates vDelta * 2.0f before squaring restLength, and binding (float)log(fStretch) and (float)log(2.0) to float locals reproduces the exact fxch st(1); fxch st(1); fdivp sequence and 16-byte loop alignment across all 407 instructions.
 */

#include "je_common.h"
#include <math.h>

struct GameVec3 {
    float x;
    float y;
    float z;

    GameVec3() {}
    GameVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    GameVec3& operator-=(const GameVec3& rhs);
    GameVec3& operator+=(const GameVec3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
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

inline float VectorDot(const GameVec3& a, const GameVec3& b) {
    return a.z * b.z + a.y * b.y + a.x * b.x;
}

extern "C" float __cdecl VectorMagnitude(const GameVec3& v);

struct Quat {
    float w;
    float x;
    float y;
    float z;

    Quat() { z = 0.0f; y = 0.0f; x = 0.0f; w = 1.0f; }

    __forceinline GameVec3 Rotate(const GameVec3& v) const {
        if (w == 1.0f || w == -1.0f) {
            return v;
        }
        float xx = x * x;
        float yy = y * y;
        float zz = z * z;
        float xy = x * y;
        float xz = x * z;
        float xw = x * w;
        float yz = y * z;
        float yw = y * w;
        float zw = z * w;
        return GameVec3(
            (((xy - zw) * v.y + (yw + xz) * v.z) - (yy + zz) * v.x) * 2.0f + v.x,
            (((yz - xw) * v.z - (xx + zz) * v.y) + (xy + zw) * v.x) * 2.0f + v.y,
            (((yz + xw) * v.y - (xx + yy) * v.z) + (xz - yw) * v.x) * 2.0f + v.z
        );
    }
};

struct CRenderNode {
    virtual void Stub00();
    virtual void Stub01();
    virtual void Stub02();
    virtual void GetWorldTransform(GameVec3* pPos, Quat* pRot); // vtable +0x0c
};

struct CAnchorConstraint {
    int m_nVertIdx;           // +0x00
    GameVec3 m_vLocalOffset;  // +0x04
    CRenderNode* m_pBoneNode; // +0x10
}; // size 0x14

struct CDistanceConstraint {
    int m_nVert0;        // +0x00
    int m_nVert1;        // +0x04
    float m_fRestLength; // +0x08
}; // size 0x0c

struct CGravityInfo {
    uint8_t m_pad00[0x44];
    float m_fIterScale; // +0x44
};

struct CModelOwner {
    uint8_t m_pad00[0x24c];
    CGravityInfo* m_pGravityInfo; // +0x24c
};

struct CDanglyMeshData {
    uint8_t m_pad00[0x130];
    CDistanceConstraint* m_pFreeConstraints; // +0x130
    int m_nNumFreeConstraints;               // +0x134
    uint8_t m_pad138[0x10];
    CDistanceConstraint* m_pPinConstraints;  // +0x148
    int m_nNumPinConstraints;                // +0x14c
    uint8_t m_pad150[0x1c];
    int m_nIterations;                       // +0x16c
};

extern float g_fFrameDeltaTime;

class CDanglyMeshNode {
public:
    uint32_t m_nPad00;
    CDanglyMeshData* m_pMeshData;  // +0x04
    uint8_t m_pad08[0x30];
    CModelOwner* m_pModel;         // +0x38
    uint8_t m_pad3C[0x44];
    GameVec3* m_pVertPositions;    // +0x80
    uint8_t m_pad84[0x08];
    CAnchorConstraint* m_pAnchors; // +0x8c
    int m_nNumAnchors;             // +0x90

    void SatisfyConstraints();
};

void CDanglyMeshNode::SatisfyConstraints() {
    CDanglyMeshData* pMesh = m_pMeshData;
    for (int i = 0; i < m_nNumAnchors; ++i) {
        CAnchorConstraint* pAnchor = &m_pAnchors[i];
        GameVec3 vBonePos(0.0f, 0.0f, 0.0f);
        Quat qBoneRot;
        pAnchor->m_pBoneNode->GetWorldTransform(&vBonePos, &qBoneRot);
        m_pVertPositions[pAnchor->m_nVertIdx] = qBoneRot.Rotate(pAnchor->m_vLocalOffset) + vBonePos;
    }

    GameVec3 vDelta(0.0f, 0.0f, 0.0f);
    float fStretch = 1.0f;
    if (pMesh->m_nNumPinConstraints != 0) {
        CDistanceConstraint* pFirst = &pMesh->m_pPinConstraints[0];
        vDelta = m_pVertPositions[pFirst->m_nVert0] - m_pVertPositions[pFirst->m_nVert1];
        float fLen = VectorMagnitude(vDelta);
        if (pFirst->m_fRestLength != 0.0f) {
            fStretch = (float)fabs(fLen - pFirst->m_fRestLength) / pFirst->m_fRestLength;
        }
    }

    float fLogStretch = (float)log(fStretch);
    float fLogTwo = (float)log(2.0);
    float fMult = fLogStretch / fLogTwo + 1.0f;
    if (fMult < 1.0f) {
        fMult = 1.0f;
    } else if (fMult > 4.0f) {
        fMult = 4.0f;
    }
    if (g_fFrameDeltaTime > 0.04f) {
        fMult = 1.0f;
    }

    float fBaseIters = (float)pMesh->m_nIterations;
    if (m_pModel->m_pGravityInfo != NULL) {
        fBaseIters *= m_pModel->m_pGravityInfo->m_fIterScale;
    }
    float fTotalIters = fBaseIters * fMult;

    for (int nIter = 0; (float)nIter < fTotalIters; ++nIter) {
        for (int j = 0; j < pMesh->m_nNumPinConstraints; ++j) {
            CDistanceConstraint* pC = &pMesh->m_pPinConstraints[j];
            vDelta = m_pVertPositions[pC->m_nVert0] - m_pVertPositions[pC->m_nVert1];
            vDelta = (vDelta * 2.0f) * ((pC->m_fRestLength * pC->m_fRestLength) / (VectorDot(vDelta, vDelta) + pC->m_fRestLength * pC->m_fRestLength) - 0.5f);
            m_pVertPositions[pC->m_nVert1] -= vDelta;
        }
        for (int j = 0; j < pMesh->m_nNumFreeConstraints; ++j) {
            CDistanceConstraint* pC = &pMesh->m_pFreeConstraints[j];
            vDelta = m_pVertPositions[pC->m_nVert1] - m_pVertPositions[pC->m_nVert0];
            float fRestSq = pC->m_fRestLength * pC->m_fRestLength;
            vDelta = vDelta * (fRestSq / (VectorDot(vDelta, vDelta) + fRestSq) - 0.5f);
            m_pVertPositions[pC->m_nVert0] -= vDelta;
            m_pVertPositions[pC->m_nVert1] += vDelta;
        }
    }
}
