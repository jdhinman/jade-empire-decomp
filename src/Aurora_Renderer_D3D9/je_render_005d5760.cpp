// Function: je_render_005d5760
// Address:  0x005d5760 (2855 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:18:04.264Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d5760
/*
 * Notes:
 * CQuad3D::ComputeClosestPoint performs a 3D point-to-quadrilateral containment test and closest-boundary projection for Aurora Engine geometry/collision queries.
 * 
 * Class & Parameters:
 * - CQuad3D (size 0x30): stores four ordered coplanar 3D vertices m_vVerts[4] at offsets +0x00, +0x0C, +0x18, and +0x24 (each GameVec3 is 12 bytes: float x, y, z).
 * - pPoint (const GameVec3*): query point in the quad's coordinate space.
 * - pOutInside (bool*): optional output receiving true if the orthogonal projection of pPoint onto the quad plane lies inside both adjacent edges of the nearest corner, false otherwise.
 * - pOutDistSq (float*): optional output receiving the squared in-plane distance from the projected point to the nearest quad boundary (edge or corner vertex).
 * - pOutClosest (GameVec3*): optional output receiving the closest boundary point on the quad (either projected onto an adjacent edge or clamped to the nearest corner vertex).
 * 
 * Algorithm & Edge Cases:
 * 1. Computes squared Euclidean distances from *pPoint to all four vertices m_vVerts[0..3] and selects the nearest vertex index nClosest (ties favor the earlier vertex via strict '<').
 * 2. Forms the two adjacent edge vectors vEdgeNext = m_vVerts[(nClosest + 1) & 3] - vCorner and vEdgePrev = m_vVerts[(nClosest - 1) & 3] - vCorner, computes the quad normal vNormal = VectorCross(&vEdgeNext, &vEdgePrev), and orthogonally projects vRel = *pPoint - vCorner onto the quad plane via vRel -= vNormal * (dot(vNormal, vRel) / dot(vNormal, vNormal)).
 * 3. Classifies vRel against both edges using PointEdgeSide (bInsideNext when >= 0, bInsidePrev when <= 0).
 * 4. If inside both edges, computes orthogonal rejections vPerp1 and vPerp2 onto vEdgeNext and vEdgePrev and reports the closer boundary edge (squared distance and closest edge point (vRel + vCorner) - vPerp).
 * 5. If outside, handles the three Voronoi regions around the nearest corner: outside vEdgeNext only (project if fT1 > 0, else clamp to vCorner), outside vEdgePrev only (project if fT2 > 0, else clamp to vCorner), or outside both edges (test fT1 > 0, else fT2 > 0, else clamp to vCorner). Early-outs cleanly when both pOutDistSq and pOutClosest are NULL.
 * 
 * Compiler Codegen Details (MSVC 7.1 /O2):
 * - Exact 0x64-byte stack frame with ebx/esi/edi saved.
 * - GameVec3's zero-initializing default constructor explains the dead zero-stores to vEdgeNext, vEdgePrev, vNormal, and vZero before first assignment, while also aligning c2.dll's SymCmp canonicalization across all 7 dot-product sites.
 * - Unrolling both 4-element loops, splitting explicit early return statements per branch (preventing tail-epilogue merging), and evaluating VecLenSq via Sqr(v.x) + Sqr(v.y) + Sqr(v.z) reproduces the exact x87 reassociation and L92/L95 instruction schedule across all 845 instructions (2,855 bytes).
 */

#include "je_common.h"

struct GameVec3 {
    float x;
    float y;
    float z;

    GameVec3() : x(0.0f), y(0.0f), z(0.0f) {}
    GameVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    void operator-=(const GameVec3& rhs);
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

inline float VecDot(const GameVec3& a, const GameVec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Sqr(float x) { return x * x; }
inline float VecLenSq(const GameVec3& v) {
    return Sqr(v.x) + Sqr(v.y) + Sqr(v.z);
}

extern "C" GameVec3 __cdecl VectorCross(const GameVec3* a, const GameVec3* b);
extern "C" int __cdecl PointEdgeSide(const GameVec3* pOrigin, const GameVec3* pEdge, const GameVec3* pPoint, const GameVec3* pNormal);

class CQuad3D {
public:
    GameVec3 m_vVerts[4];

    void ComputeClosestPoint(const GameVec3* pPoint, bool* pOutInside, float* pOutDistSq, GameVec3* pOutClosest);
};

void CQuad3D::ComputeClosestPoint(const GameVec3* pPoint, bool* pOutInside, float* pOutDistSq, GameVec3* pOutClosest) {
    int i;
    GameVec3 vRel;
    GameVec3 vEdgeNext;
    GameVec3 vEdgePrev;
    GameVec3 vPerp1;
    GameVec3 vPerp2;
    GameVec3 vNormal;
    float aDistSq[4];
    GameVec3 vZero;
    for (i = 0; i < 4; ++i) {
        vRel = *pPoint - m_vVerts[i];
        aDistSq[i] = VecLenSq(vRel);
    }

    int nClosest = 0;
    for (i = 1; i < 4; ++i) {
        if (aDistSq[i] < aDistSq[nClosest]) {
            nClosest = i;
        }
    }

    const GameVec3& vCorner = m_vVerts[nClosest];
    vEdgeNext = m_vVerts[(nClosest + 1) & 3] - vCorner;
    vEdgePrev = m_vVerts[(nClosest - 1) & 3] - vCorner;
    vRel = *pPoint - vCorner;
    vNormal = VectorCross(&vEdgeNext, &vEdgePrev);

    vRel -= vNormal * (VecDot(vNormal, vRel) / VecDot(vNormal, vNormal));

    bool bInsideNext = (PointEdgeSide(&vZero, &vEdgeNext, &vRel, &vNormal) >= 0);
    bool bInsidePrev = (PointEdgeSide(&vZero, &vEdgePrev, &vRel, &vNormal) <= 0);

    if (bInsideNext && bInsidePrev) {
        if (pOutInside != NULL) {
            *pOutInside = true;
        }
        if (pOutDistSq != NULL || pOutClosest != NULL) {
            vPerp1 = vRel - vEdgeNext * (VecDot(vEdgeNext, vRel) / VecDot(vEdgeNext, vEdgeNext));
            float fDistSq1 = VecDot(vPerp1, vPerp1);
            vPerp2 = vRel - vEdgePrev * (VecDot(vEdgePrev, vRel) / VecDot(vEdgePrev, vEdgePrev));
            float fDistSq2 = VecDot(vPerp2, vPerp2);
            if (fDistSq1 < fDistSq2) {
                if (pOutDistSq != NULL) {
                    *pOutDistSq = fDistSq1;
                }
                if (pOutClosest != NULL) {
                    *pOutClosest = (vRel + vCorner) - vPerp1;
                }
                return;
            } else {
                if (pOutDistSq != NULL) {
                    *pOutDistSq = fDistSq2;
                }
                if (pOutClosest != NULL) {
                    *pOutClosest = (vRel + vCorner) - vPerp2;
                }
                return;
            }
        }
        return;
    } else {
        if (pOutInside != NULL) {
            *pOutInside = false;
        }
        if (pOutDistSq != NULL || pOutClosest != NULL) {
            if (bInsidePrev) {
                float fT1 = VecDot(vEdgeNext, vRel) / VecDot(vEdgeNext, vEdgeNext);
                if (fT1 > 0.0f) {
                    vPerp1 = vRel - vEdgeNext * fT1;
                    if (pOutDistSq != NULL) {
                        *pOutDistSq = VecDot(vPerp1, vPerp1);
                    }
                    if (pOutClosest != NULL) {
                        *pOutClosest = (vRel + vCorner) - vPerp1;
                    }
                    return;
                } else {
                    if (pOutDistSq != NULL) {
                        *pOutDistSq = VecLenSq(vRel);
                    }
                    if (pOutClosest != NULL) {
                        *pOutClosest = vCorner;
                    }
                    return;
                }
            } else if (bInsideNext) {
                float fT2 = VecDot(vEdgePrev, vRel) / VecDot(vEdgePrev, vEdgePrev);
                if (fT2 > 0.0f) {
                    vPerp2 = vRel - vEdgePrev * fT2;
                    if (pOutDistSq != NULL) {
                        *pOutDistSq = VecDot(vPerp2, vPerp2);
                    }
                    if (pOutClosest != NULL) {
                        *pOutClosest = (vRel + vCorner) - vPerp2;
                    }
                    return;
                } else {
                    if (pOutDistSq != NULL) {
                        *pOutDistSq = VecLenSq(vRel);
                    }
                    if (pOutClosest != NULL) {
                        *pOutClosest = vCorner;
                    }
                    return;
                }
            } else {
                float fT1 = VecDot(vEdgeNext, vRel) / VecDot(vEdgeNext, vEdgeNext);
                float fT2 = VecDot(vEdgePrev, vRel) / VecDot(vEdgePrev, vEdgePrev);
                if (fT1 > 0.0f) {
                    vPerp1 = vRel - vEdgeNext * fT1;
                    if (pOutDistSq != NULL) {
                        *pOutDistSq = VecDot(vPerp1, vPerp1);
                    }
                    if (pOutClosest != NULL) {
                        *pOutClosest = (vRel + vCorner) - vPerp1;
                    }
                    return;
                } else if (fT2 > 0.0f) {
                    vPerp2 = vRel - vEdgePrev * fT2;
                    if (pOutDistSq != NULL) {
                        *pOutDistSq = VecDot(vPerp2, vPerp2);
                    }
                    if (pOutClosest != NULL) {
                        *pOutClosest = (vRel + vCorner) - vPerp2;
                    }
                    return;
                } else {
                    if (pOutDistSq != NULL) {
                        *pOutDistSq = VecLenSq(vRel);
                    }
                    if (pOutClosest != NULL) {
                        *pOutClosest = vCorner;
                    }
                }
            }
        }
    }
}
