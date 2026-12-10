// Function: je_ai_00477230
// Address:  0x00477230 (354 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:13:36.392Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00477230
/*
 * Notes:
 * CGridPathfinder::CheckLineOfSight (AI_Pathing_WalkMesh.cpp, 0x00477230, 354 bytes) performs a 2D ray-march across the walkmesh pathfinding grid between two world-space endpoints to verify uninterrupted passability within a target walkmesh region.
 * 
 * Parameters (thiscall, ret 0x14):
 * - pStart, pEnd (SVector3*): World-space start and end points.
 * - fUnusedA, fUnusedB (float): Reserved unused parameters.
 * - nRegionId (uint8_t): Required walkmesh region/island byte for every sampled grid cell.
 * 
 * Key struct fields:
 * - CGridPathfinder::m_pGrid (+0x04): CPathGrid* containing m_pRegionMap (+0x14, uint8_t array), m_pBlockedBits (+0x18, optional uint32_t obstacle bitset), and m_fCellSize (+0x1C, step distance per cell).
 * 
 * Algorithm and side effects:
 * 1. Computes segment length fDist = ComputeVectorLength(pEnd - pStart) and parametric step fStepT = m_pGrid->m_fCellSize / fDist.
 * 2. Computes per-step XY increments via linear interpolation at t = fStepT minus pStart.
 * 3. Steps fStepIndex = 0, 1, 2, ... while fStepIndex * fStepT <= 1.0:
 *    - Looks up nCell = m_pGrid->GetCellAt(vCur.x, vCur.y, 0); returns 0 if -1.
 *    - If m_pBlockedBits is non-null, returns 0 if bit (nCell & 31) of m_pBlockedBits[nCell >> 5] is set.
 *    - Reads m_pRegionMap[nCell]; returns 0 if > 0xFD (impassable sentinel) or != nRegionId.
 *    - Advances vCur.x and vCur.y by (fStepX, fStepY).
 * 4. Returns 1 when the full segment clears all checks.
 * 
 * Compiler codegen notes:
 * Double-precision comparison against 1.0 (0x6e3568) reproduces fcomp QWORD PTR + test ah, 0x41 + jp/jnp in both the pre-loop guard and loop tail.
 */

struct SVector3 {
    float x;
    float y;
    float z;
    SVector3() {}
    SVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    SVector3 operator-(const SVector3& r) const { return SVector3(x - r.x, y - r.y, z - r.z); }
};

extern "C" float ComputeVectorLength(const SVector3* pVec);

class CPathGrid {
public:
    uint32_t m_pad00[5];
    uint8_t* m_pRegionMap;    // +0x14
    uint32_t* m_pBlockedBits; // +0x18
    float m_fCellSize;        // +0x1C

    uint32_t GetCellAt(float fX, float fY, int nFlags);

    int IsBlocked(uint32_t nCell) const
    {
        if (m_pBlockedBits != 0) {
            return ((m_pBlockedBits[nCell >> 5] & (1u << (nCell & 0x1F))) != 0) ? 1 : 0;
        }
        return 0;
    }
};

class CGridPathfinder {
public:
    uint32_t m_pad00;
    CPathGrid* m_pGrid; // +0x04

    int CheckLineOfSight(SVector3* pStart, SVector3* pEnd, int nUnusedA, uint8_t nRegionId, int nUnusedB);
};

int CGridPathfinder::CheckLineOfSight(SVector3* pStart, SVector3* pEnd, int nUnusedA, uint8_t nRegionId, int nUnusedB)
{
    SVector3 vCur = *pStart;
    float fDist = ComputeVectorLength(&(*pEnd - *pStart));
    float fStepT = m_pGrid->m_fCellSize / fDist;
    float fStepIndex = 0.0f;

    SVector3 vStep;
    vStep.x = (1.0f - fStepT) * pStart->x + fStepT * pEnd->x;
    vStep.y = (1.0f - fStepT) * pStart->y + fStepT * pEnd->y;
    vStep.x -= pStart->x;
    vStep.y -= pStart->y;

    while (fStepIndex * fStepT <= 1.0) {
        uint32_t nCell = m_pGrid->GetCellAt(vCur.x, vCur.y, 0);
        if (nCell == 0xFFFFFFFF) {
            return 0;
        }

        if (m_pGrid->IsBlocked(nCell)) {
            return 0;
        }

        uint8_t nCellRegion = m_pGrid->m_pRegionMap[nCell];
        if (nCellRegion > 0xFD || nCellRegion != nRegionId) {
            return 0;
        }

        vCur.x += vStep.x;
        vCur.y += vStep.y;
        fStepIndex += 1.0f;
    }

    return 1;
}
