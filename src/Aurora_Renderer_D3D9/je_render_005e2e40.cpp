// Function: je_render_005e2e40
// Address:  0x005e2e40 (334 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:01:29.522Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e2e40
/*
 * Notes:
 * CQuadBounds::ComputeExpandedBounds (0x005e2e40, 334 B, Aurora_Renderer_D3D9.cpp) computes the axis-aligned 3D bounding box enclosing a four-vertex quad/portal stored at +0x6C and uniformly expands the resulting min/max extents by a scalar margin.
 * 
 * Parameters and key class layout:
 * - pOutMin (SVector3*): receives the expanded minimum corner (minX - fMargin, minY - fMargin, minZ - fMargin).
 * - pOutMax (SVector3*): receives the expanded maximum corner (maxX + fMargin, maxY + fMargin, maxZ + fMargin).
 * - fMargin (float): uniform half-thickness/padding subtracted from each minimum axis and added to each maximum axis.
 * - CQuadBounds::m_points (+0x6C): CPointList subobject whose GetPoint(int nIndex) method (0x005d6290) returns a pointer to the i-th 12-byte SVector3 vertex.
 * 
 * Algorithm & side effects:
 * 1. Reads vertex 0 from m_points.GetPoint(0) into local SVector3 vPt and initializes six scalar float bounds via chained assignments: fMinX = fMaxX = vPt.x, fMinY = fMaxY = vPt.y, fMinZ = fMaxZ = vPt.z.
 * 2. Loops i from 1 to 3, fetching each remaining vertex into vPt and updating fMinX/fMaxX, fMinY/fMaxY, and fMinZ/fMaxZ using MinFloat (a < b ? a : b) and MaxFloat (a > b ? a : b).
 * 3. Subtracts fMargin from (fMinX, fMinY, fMinZ) into *pOutMin and adds fMargin to (fMaxX, fMaxY, fMaxZ) into *pOutMax.
 * 
 * Compiler codegen details:
 * - Using six separate scalar float locals rather than two SVector3 structs places vPt at [esp+0x20..0x28], fMinX/Y/Z at [esp+0x8..0x10], and fMaxX/Y/Z at [esp+0x14..0x1c].
 * - Chained assignments fMinX = fMaxX = vPt.x reproduce the exact 17-instruction prologue copy schedule, while MinFloat/MaxFloat emit test ah, 0x5; jnp and test ah, 0x41; je identically on MSVC 7.1 /O2.
 */

struct SVector3 {
    float x;
    float y;
    float z;
};

class CPointList {
public:
    const SVector3* GetPoint(int nIndex) const;
};

class CQuadBounds {
public:
    uint32_t m_pad00[0x6C / 4];
    CPointList m_points; // +0x6C

    void ComputeExpandedBounds(SVector3* pOutMin, SVector3* pOutMax, float fMargin) const;
};

static inline float MinFloat(float a, float b)
{
    return (a < b) ? a : b;
}

static inline float MaxFloat(float a, float b)
{
    return (a > b) ? a : b;
}

void CQuadBounds::ComputeExpandedBounds(SVector3* pOutMin, SVector3* pOutMax, float fMargin) const
{
    SVector3 vPt = *m_points.GetPoint(0);
    float fMinX, fMinY, fMinZ, fMaxX, fMaxY, fMaxZ;
    fMinX = fMaxX = vPt.x;
    fMinY = fMaxY = vPt.y;
    fMinZ = fMaxZ = vPt.z;

    for (int i = 1; i < 4; ++i) {
        vPt = *m_points.GetPoint(i);
        fMinX = MinFloat(fMinX, vPt.x);
        fMaxX = MaxFloat(fMaxX, vPt.x);
        fMinY = MinFloat(fMinY, vPt.y);
        fMaxY = MaxFloat(fMaxY, vPt.y);
        fMinZ = MinFloat(fMinZ, vPt.z);
        fMaxZ = MaxFloat(fMaxZ, vPt.z);
    }

    pOutMin->x = fMinX - fMargin;
    pOutMin->y = fMinY - fMargin;
    pOutMin->z = fMinZ - fMargin;

    pOutMax->x = fMaxX + fMargin;
    pOutMax->y = fMaxY + fMargin;
    pOutMax->z = fMaxZ + fMargin;
}
