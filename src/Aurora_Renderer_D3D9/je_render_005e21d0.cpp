// Function: je_render_005e21d0
// Address:  0x005e21d0 (350 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:45:00.798Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e21d0
/*
 * Notes:
 * CAurCapsuleNode::TestSegmentCollision tests whether a 3D line segment intersects this collision capsule node and, upon intersection, computes a depenetrated push-out point slightly outside the capsule surface.
 * 
 * Signature & Parameters:
 * - this (ECX): CAurCapsuleNode* holding SAurCapsuleHeader* m_pHeader (+0x04, containing m_fPrimaryRadius at +0x48 and m_fSecondaryRadius at +0x4c), CAurParentNode* m_pParent (+0x38, holding uniform scale m_fScale at +0x238), and capsule axis endpoints CVector m_vEndA (+0x44) and CVector m_vEndB (+0x6c).
 * - pSegA (esp+0x04), pSegB (esp+0x08): const CVector* endpoints of the query segment.
 * - pOutPos (esp+0x0c): CVector* receiving the resolved push-out position when an intersection occurs.
 * - bUsePrimaryRadius (esp+0x10): bool selecting m_fPrimaryRadius when true or m_fSecondaryRadius when false.
 * 
 * Algorithm & Side Effects:
 * 1. Computes effective capsule radius fRadius = GetScale() * (bUsePrimaryRadius ? m_fPrimaryRadius : m_fSecondaryRadius), defaulting scale to 1.0f if m_pParent is null.
 * 2. Calls AurClosestPointsSegments(pSegA, pSegB, &m_vEndA, &m_vEndB, &vPtOnSeg, &vPtOnCap) to obtain closest points on both segments and their squared separation fDistSq.
 * 3. If fDistSq <= fRadius * fRadius, writes *pOutPos = (AurNormalizeVector(vPtOnSeg - vPtOnCap) * fRadius) * 1.001f + vPtOnCap (applying a 0.1% margin to prevent grazing re-penetration) and returns true; otherwise returns false without modifying *pOutPos.
 * 
 * Codegen Details:
 * Inlining GetScale() inside both branches of if (bUsePrimaryRadius) reproduces the duplicated fmul [eax+0x48] vs shared fmul [edx+0x4c], reuses the bUsePrimaryRadius stack slot [esp+0x40] for fRadius, and matches all 42 x87 FP instructions with zero callee-saved pushes.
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
    float AurClosestPointsSegments(
        const CVector* pSegA,
        const CVector* pSegB,
        const CVector* pCapA,
        const CVector* pCapB,
        CVector* pOutSeg,
        CVector* pOutCap);
    CVector AurNormalizeVector(const CVector& v);
}

struct SAurCapsuleHeader {
    int m_nPad0[18];
    float m_fPrimaryRadius;
    float m_fSecondaryRadius;
};

struct CAurParentNode {
    int m_nPad0[142];
    float m_fScale;
};

class CAurCapsuleNode {
public:
    int m_nPad0;
    SAurCapsuleHeader* m_pHeader;
    int m_nPad8[12];
    CAurParentNode* m_pParent;
    int m_nPad3c[2];
    CVector m_vEndA;
    int m_nPad50[7];
    CVector m_vEndB;

    float GetScale() const {
        return (m_pParent != 0) ? m_pParent->m_fScale : 1.0f;
    }

    bool TestSegmentCollision(const CVector* pSegA, const CVector* pSegB, CVector* pOutPos, bool bUsePrimaryRadius);
};

bool CAurCapsuleNode::TestSegmentCollision(const CVector* pSegA, const CVector* pSegB, CVector* pOutPos, bool bUsePrimaryRadius) {
    CVector vPtOnSeg(0.0f, 0.0f, 0.0f);
    CVector vPtOnCap(0.0f, 0.0f, 0.0f);

    float fRadius;
    if (bUsePrimaryRadius) {
        fRadius = GetScale() * m_pHeader->m_fPrimaryRadius;
    } else {
        fRadius = GetScale() * m_pHeader->m_fSecondaryRadius;
    }

    float fDistSq = AurClosestPointsSegments(pSegA, pSegB, &m_vEndA, &m_vEndB, &vPtOnSeg, &vPtOnCap);
    if (fDistSq <= fRadius * fRadius) {
        *pOutPos = (AurNormalizeVector(vPtOnSeg - vPtOnCap) * fRadius) * 1.001f + vPtOnCap;
        return true;
    }
    return false;
}
