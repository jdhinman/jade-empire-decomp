// Function: je_anim_004fe650
// Address:  0x004fe650 (269 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:56:09.456Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fe650
/*
 * Notes:
 * CPolygon2D::IntersectSegment tests a 2D line segment against all closed perimeter edges of a polygon, returning 1 on the first edge intersection and optionally outputting both the intersection point and unit 2D edge normal.
 * 
 * Parameters & Layout:
 * - this (ECX): CPolygon2D* holding m_pVertices (CFloatVec3* at +0x04, stride 0x0C bytes) and m_nNumVertices (int32_t at +0x08).
 * - vStart ([esp+4]), vEnd ([esp+8]): const CFloatVec3& endpoints of the query segment.
 * - pOutHit ([esp+0xC]): optional CFloatVec3* receiving the hit position.
 * - pOutNormal ([esp+0x10]): optional CFloatVec3* receiving the normalized perpendicular edge normal (edge.y, -edge.x, 0).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes bHit = 0, caches pVertices = m_pVertices, and default-initializes vHit to (0, 0, 0).
 * 2. Loops i from 0 to m_nNumVertices - 1, wrapping nNext to 0 on the final vertex. Calls cdecl IntersectSegments2D(vStart, vEnd, pVertices[i], pVertices[nNext], &vHit, 0, 0, 0, 0).
 * 3. On the first hit, sets bHit = 1, copies vHit to *pOutHit if non-null, computes vEdge = pVertices[nNext] - pVertices[i], stores CFloatVec3(vEdge.y, -vEdge.x, 0.0f) into *pOutNormal and invokes pOutNormal->Normalize() if non-null, then breaks.
 * 4. Returns bHit.
 * 
 * Codegen Details:
 * Declaring bHit = 0 before default-constructing vHit reuses zeroed EDX for all three vHit fields, caching pVertices keeps it in EBP across the loop, and using constructor-return CFloatVec3::operator- matches all 100 instructions identically.
 */

struct CFloatVec3 {
    float x;
    float y;
    float z;

    CFloatVec3() : x(0.0f), y(0.0f), z(0.0f) {}
    CFloatVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CFloatVec3 operator-(const CFloatVec3& rhs) const {
        return CFloatVec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    void Normalize();
};

extern "C" int32_t IntersectSegments2D(
    const CFloatVec3& vStart1,
    const CFloatVec3& vEnd1,
    const CFloatVec3& vStart2,
    const CFloatVec3& vEnd2,
    CFloatVec3* pOutHit,
    void* pUnused1,
    void* pUnused2,
    void* pUnused3,
    void* pUnused4
);

class CPolygon2D {
public:
    uint32_t m_pad00;
    CFloatVec3* m_pVertices;
    int32_t m_nNumVertices;

    int32_t IntersectSegment(
        const CFloatVec3& vStart,
        const CFloatVec3& vEnd,
        CFloatVec3* pOutHit,
        CFloatVec3* pOutNormal
    );
};

int32_t CPolygon2D::IntersectSegment(
    const CFloatVec3& vStart,
    const CFloatVec3& vEnd,
    CFloatVec3* pOutHit,
    CFloatVec3* pOutNormal
) {
    int32_t bHit = 0;
    CFloatVec3* pVertices = m_pVertices;
    CFloatVec3 vHit;

    for (int32_t i = 0; i < m_nNumVertices; ++i) {
        int32_t nNext = (i != m_nNumVertices - 1) ? (i + 1) : 0;
        if (IntersectSegments2D(vStart, vEnd, pVertices[i], pVertices[nNext], &vHit, 0, 0, 0, 0)) {
            bHit = 1;
            if (pOutHit) {
                *pOutHit = vHit;
            }
            if (pOutNormal) {
                CFloatVec3 vEdge = pVertices[nNext] - pVertices[i];
                *pOutNormal = CFloatVec3(vEdge.y, -vEdge.x, 0.0f);
                pOutNormal->Normalize();
            }
            break;
        }
    }

    return bHit;
}
