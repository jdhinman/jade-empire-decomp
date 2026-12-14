// Function: je_game_006861c0
// Address:  0x006861c0 (117 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:56:07.592Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006861c0
/*
 * Notes:
 * CBoundingSphere::IntersectsSphere (VA 0x006861c0, Aurora_GameLogic.cpp) is a __thiscall (1 stack arg, ret 0x4) bounding-sphere overlap test that returns true if the Euclidean distance between two spheres' centers is strictly less than the sum of their radii.
 * 
 * Struct Layout:
 * - this+0x0c: float m_fRadius (sphere radius).
 * - GetCenter() (VA 0x00685c00, __thiscall, sret CVector): returns the 3D world-space center of the bounding sphere.
 * 
 * Parameters & Return Value:
 * - pOther (esp+0x4): const CBoundingSphere* to test against this sphere.
 * - Returns bool (al = 1 if overlapping, 0 otherwise).
 * 
 * Algorithm & Edge Cases:
 * 1. Retrieves both sphere centers via GetCenter() into stack temporaries and computes vDiff = pOther->GetCenter() - this->GetCenter().
 * 2. Computes fSumRadius = pOther->m_fRadius + this->m_fRadius and spills it to [esp+0x38] (reusing the dead parameter slot) before calling VectorLength(&vDiff) (VA 0x005c09a0).
 * 3. Compares the returned distance against fSumRadius with fcomp; test ah, 0x5; jp, returning true on strict inequality (<) and false on tangent or separated spheres.
 * 
 * Codegen Notes:
 * Computing fSumRadius into a local before VectorLength and using an explicit if (...) return true; return false; reproduces all 43 instructions (stack_delta=0) under MSVC 7.1 (/O2 /Ob2), including mov al, 1 / xor al, al.
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

static inline CVector operator-(const CVector& a, const CVector& b) {
    return CVector(a.x - b.x, a.y - b.y, a.z - b.z);
}

extern float VectorLength(const CVector& v);

class CBoundingSphere {
public:
    unsigned char m_pad00[0x0c];
    float m_fRadius;

    CVector GetCenter() const;
    bool IntersectsSphere(const CBoundingSphere* pOther) const;
};

bool CBoundingSphere::IntersectsSphere(const CBoundingSphere* pOther) const {
    CVector vDiff = pOther->GetCenter() - GetCenter();
    float fSumRadius = pOther->m_fRadius + m_fRadius;
    if (VectorLength(vDiff) < fSumRadius) {
        return true;
    }
    return false;
}
