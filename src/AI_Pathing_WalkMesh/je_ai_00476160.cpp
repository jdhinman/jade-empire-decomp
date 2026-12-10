// Function: je_ai_00476160
// Address:  0x00476160 (321 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:05:37.961Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00476160
/*
 * Notes:
 * CHexPathGrid::IsPointInsideHex (AI_Pathing_WalkMesh.cpp, 0x00476160) tests whether a 2D world coordinate (fX, fY) lies inside the specified hexagonal pathfinding grid cell.
 * 
 * Parameters (__thiscall, ret 0xC):
 * - this (ECX): CHexPathGrid containing m_fHexRadiusSq (squared circumradius of a hex cell) at offset +0x1C.
 * - nHexIndex (esp+0x4): zero-based hex cell index; -1 (0xFFFFFFFF) represents an invalid cell and returns 0 immediately.
 * - fX, fY (esp+0x8, esp+0xC): 2D test point coordinates in world space.
 * 
 * Algorithm:
 * 1. Initializes a local CVector3 vPoint to (0, 0, 0) and rejects nHexIndex == -1.
 * 2. Fetches the cell center via GetHexCenter(nHexIndex) (0x00475F80) and performs a fast bounding-circle reject: (fX - vCenter.x)^2 + (fY - vCenter.y)^2 > m_fHexRadiusSq returns 0.
 * 3. Sets vPoint = (fX, fY, 0.0f) and iterates over the six triangular wedges i = 0..5 formed by (vCenter, GetHexVertex(nHexIndex, i), GetHexVertex(nHexIndex, (i + 1) % 6)) (0x00476040).
 * 4. For each wedge, calls the inlined IsPointInTriangle helper, which evaluates ComputeEdgeCrossSign (0x00475C90) against all three triangle edges and returns 1 as soon as all three side-test results match. Returns 0 if no wedge contains the point.
 * 
 * Codegen notes:
 * Because ComputeEdgeCrossSign (0x00475C90) is a non-static same-TU helper that reads its const CVector3& arguments without escaping their addresses while calling external CrossProduct (0x005C0C00), MSVC 7.1 (/O2) proves vCenter cannot alias GetHexCenter's return pointer (scheduling all three dword loads edx/ecx/eax before stores) while still keeping all three ComputeEdgeCrossSign calls eager before the comparisons (add esp, 0x30).
 */

struct CVector3 {
    float x;
    float y;
    float z;
};

extern CVector3 __cdecl CrossProduct(const CVector3& vA, const CVector3& vB);

__declspec(noinline) int __cdecl ComputeEdgeCrossSign(
    const CVector3& vPoint,
    const CVector3& vVertexA,
    const CVector3& vVertexB,
    const CVector3& vVertexC)
{
    CVector3 vEdge;
    vEdge.x = vVertexC.x - vVertexB.x;
    vEdge.y = vVertexC.y - vVertexB.y;
    vEdge.z = 0.0f;

    CVector3 vToPoint;
    vToPoint.x = vPoint.x - vVertexB.x;
    vToPoint.y = vPoint.y - vVertexB.y;
    vToPoint.z = 0.0f;

    CVector3 vToRef;
    vToRef.x = vVertexA.x - vVertexB.x;
    vToRef.y = vVertexA.y - vVertexB.y;
    vToRef.z = 0.0f;

    CVector3 vCross1 = CrossProduct(vEdge, vToPoint);
    CVector3 vCross2 = CrossProduct(vEdge, vToRef);
    return (vCross1.x * vCross2.x + vCross1.y * vCross2.y + vCross1.z * vCross2.z >= 0.0f) ? 1 : 0;
}

static inline int IsPointInTriangle(
    const CVector3& vPoint,
    const CVector3& vA,
    const CVector3& vB,
    const CVector3& vC)
{
    int nSign0 = ComputeEdgeCrossSign(vPoint, vB, vC, vA);
    int nSign1 = ComputeEdgeCrossSign(vPoint, vC, vB, vA);
    int nSign2 = ComputeEdgeCrossSign(vPoint, vA, vB, vC);
    if (nSign0 == nSign1 && nSign1 == nSign2) {
        return 1;
    }
    return 0;
}

class CHexPathGrid {
public:
    uint32_t m_pad00[7];
    float m_fHexRadiusSq; // 0x1C

    CVector3 GetHexCenter(int nHexIndex);
    CVector3 GetHexVertex(int nHexIndex, int nVertexIndex);
    int IsPointInsideHex(int nHexIndex, float fX, float fY);
};

int CHexPathGrid::IsPointInsideHex(int nHexIndex, float fX, float fY)
{
    CVector3 vPoint;
    vPoint.x = 0.0f;
    vPoint.y = 0.0f;
    vPoint.z = 0.0f;

    if (nHexIndex == -1) {
        return 0;
    }

    CVector3 vCenter;
    vCenter = GetHexCenter(nHexIndex);

    float fDeltaY = fY - vCenter.y;
    float fDeltaX = fX - vCenter.x;
    if (fDeltaX * fDeltaX + fDeltaY * fDeltaY > m_fHexRadiusSq) {
        return 0;
    }

    vPoint.x = fX;
    vPoint.y = fY;
    vPoint.z = 0.0f;

    for (int i = 0; i < 6; ++i) {
        int nNext = i + 1;
        if (nNext == 6) {
            nNext = 0;
        }
        if (IsPointInTriangle(vPoint, vCenter, GetHexVertex(nHexIndex, i), GetHexVertex(nHexIndex, nNext))) {
            return 1;
        }
    }

    return 0;
}
