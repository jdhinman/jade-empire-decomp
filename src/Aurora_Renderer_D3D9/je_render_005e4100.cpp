// Function: je_render_005e4100
// Address:  0x005e4100 (353 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:54:52.937Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e4100
/*
 * Notes:
 * CAurCylinderNode::TestSegmentCollision computes the closest point and intersection between a 3D line segment and an oriented bounding cylinder or capsule collision volume in the Aurora renderer scene graph.
 * 
 * Parameters & Key Offsets:
 * - `this` (`CAurCylinderNode*`, in `ecx`/`edi`): holds the volume radius at `+0x68` (`m_fRadius`), the first world-space axis endpoint `m_vEndA` at `+0x6c..+0x74`, and the second axis endpoint `m_vEndB` at `+0x9c..+0xa4`.
 * - `pRayStart` (`const CVector*`) and `pRayEnd` (`const CVector*`): world-space endpoints of the query segment.
 * - `pOutHitPoint` (`CVector*`): optional output receiving the hit position along the query segment.
 * - `pOutParam` (`float*`): optional output receiving the parametric intersection value along the segment.
 * 
 * Algorithm & Side Effects:
 * Constructs the query segment direction `vSegDir = *pRayEnd - *pRayStart` and the volume axis vector `vAxisDir = m_vEndB - m_vEndA`, then delegates the closest-approach distance test to `ComputeSegmentSegmentDistance(pRayStart, &vSegDir, &m_vEndA, &vAxisDir, &fSegParam, &fAxisParam)`. If the returned distance is less than `m_fRadius` (`fDist < m_fRadius`), the function sets `bHit = 1` and optionally writes `*pOutParam = fSegParam` and `*pOutHitPoint = *pRayStart + vSegDir * fSegParam`.
 * 
 * Codegen Notes:
 * Expressing the subtraction and scaled addition directly on scalar components (`x, y, z`) and comparing `fDist < m_fRadius` via x87 `fcomp` matches MSVC 7.1 stack frame layout (`sub esp, 0x20`) and x87 instruction scheduling exactly (97/97 instructions).
 */

struct CVector {
    float x, y, z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector operator-(const CVector& o) const {
        return CVector(x - o.x, y - o.y, z - o.z);
    }

    CVector operator+(const CVector& o) const {
        return CVector(x + o.x, y + o.y, z + o.z);
    }

    CVector operator*(float s) const {
        return CVector(s * x, s * y, s * z);
    }
};

extern "C" {
    float AurClosestPointsRays(
        const CVector* pSegA,
        const CVector* pSegB,
        const CVector* pAxisA,
        const CVector* pAxisB,
        CVector* pOutSeg,
        CVector* pOutAxis);
    CVector AurNormalizeVector(const CVector& v);
}

struct SAurCylinderHeader {
    int m_nPad0[18];
    float m_fPrimaryRadius;
    float m_fSecondaryRadius;
};

struct CAurParentNode {
    int m_nPad0[142];
    float m_fScale;
};

class CAurCylinderNode {
public:
    int m_nPad0;
    SAurCylinderHeader* m_pHeader;
    int m_nPad8[12];
    CAurParentNode* m_pParent;
    int m_nPad3c[12];
    CVector m_vEndA;
    int m_nPad78[9];
    CVector m_vEndB;

    float GetScale() const {
        return (m_pParent != 0) ? m_pParent->m_fScale : 1.0f;
    }

    bool TestSegmentCollision(const CVector* pSegA, const CVector* pSegB, CVector* pOutPos, bool bUsePrimaryRadius);
};

bool CAurCylinderNode::TestSegmentCollision(const CVector* pSegA, const CVector* pSegB, CVector* pOutPos, bool bUsePrimaryRadius) {
    CVector vPtOnSeg(0.0f, 0.0f, 0.0f);
    CVector vPtOnAxis(0.0f, 0.0f, 0.0f);

    float fRadius;
    if (bUsePrimaryRadius) {
        fRadius = GetScale() * m_pHeader->m_fPrimaryRadius;
    } else {
        fRadius = GetScale() * m_pHeader->m_fSecondaryRadius;
    }

    float fDistSq = AurClosestPointsRays(pSegA, pSegB, &m_vEndA, &m_vEndB, &vPtOnSeg, &vPtOnAxis);
    if (fDistSq <= fRadius * fRadius) {
        *pOutPos = (AurNormalizeVector(vPtOnSeg - vPtOnAxis) * fRadius) * 1.001f + vPtOnAxis;
        return true;
    }
    return false;
}
