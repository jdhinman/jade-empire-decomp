// Function: je_crt_0040f550
// Address:  0x0040f550 (334 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:55:59.592Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040f550
/*
 * Notes:
 * CAreaWalkmesh::FindRoomAtPoint (0x0040f550, 334 B, Engine_Runtime_CRT.cpp) locates the area room walkmesh containing a world-space point by casting a vertical ray segment from z + 1000.0f down to z - 1000.0f against each room's 2D XY bounding box and walkmesh geometry.
 * 
 * Parameters and key struct layouts:
 * - pPoint (const SVector3*): query position (x, y, z).
 * - pOutHit (CWalkmeshHitInfo*): optional output hit-info structure (0x24 bytes); if null, falls back to a stack-allocated CWalkmeshHitInfo initialized with (-1, 1), Reset(-1, 1), and m_nFlags = 0.
 * - pIgnoreRoom (CWalkmeshRoom*): optional room pointer to skip during search.
 * - CAreaWalkmesh: m_pRooms at +0x1C4 (array of 0x1B4-byte CWalkmeshRoom instances) and m_nRoomCount at +0x20C.
 * - CWalkmeshRoom (size 0x1B4): axis-aligned bounding box m_vMin at +0x48 and m_vMax at +0x54; IntersectSegment(SVector3 vStart, SVector3 vEnd, CWalkmeshHitInfo* pOutHit) tests the vertical segment.
 * 
 * Algorithm & side effects:
 * 1. Constructs vertical segment endpoints vHigh = (x, y, z + 1000.0f) and vLow = (x, y, z - 1000.0f).
 * 2. Initializes the fallback CWalkmeshHitInfo on the stack and binds pOutHit to it when null.
 * 3. Iterates i from 0 to m_nRoomCount - 1, testing XY AABB containment (m_vMin.x <= x <= m_vMax.x and m_vMin.y <= y <= m_vMax.y) and &m_pRooms[i] != pIgnoreRoom before calling m_pRooms[i].IntersectSegment(vHigh, vLow, pOutHit).
 * 4. Returns &m_pRooms[i] for the first intersecting room, or null if none match.
 * 
 * Compiler codegen details:
 * - Declaring CWalkmeshRoom* pResult = 0 before the null check on pOutHit and indexing m_pRooms[i] directly without a local room pointer assigns ebx=this, edi=i, ebp=pOutHit, esi=pPoint, spills the 0x1B4 loop stride to [esp+0x50], and emits the exact shift-add multiplication sequence for &m_pRooms[i].
 */

struct SVector3 {
    float x;
    float y;
    float z;
};

struct CWalkmeshHitInfo {
    int m_nFlags;
    int m_nField04;
    uint32_t m_pad08[7]; // total size = 0x24

    CWalkmeshHitInfo(int nMask, int bFlag);
    void Reset(int nMask, int bFlag);
};

class CWalkmeshRoom {
public:
    uint32_t m_pad00[0x48 / 4];
    SVector3 m_vMin; // +0x48
    SVector3 m_vMax; // +0x54
    uint32_t m_pad60[(0x1B4 - 0x60) / 4];

    int IntersectSegment(SVector3 vStart, SVector3 vEnd, CWalkmeshHitInfo* pOutHit);
};

class CAreaWalkmesh {
public:
    uint32_t m_pad00[0x1C4 / 4];
    CWalkmeshRoom* m_pRooms; // +0x1C4
    uint32_t m_pad1C8[(0x20C - 0x1C8) / 4];
    int m_nRoomCount;        // +0x20C

    CWalkmeshRoom* FindRoomAtPoint(const SVector3* pPoint, CWalkmeshHitInfo* pOutHit, CWalkmeshRoom* pIgnoreRoom);
};

CWalkmeshRoom* CAreaWalkmesh::FindRoomAtPoint(const SVector3* pPoint, CWalkmeshHitInfo* pOutHit, CWalkmeshRoom* pIgnoreRoom)
{
    SVector3 vHigh;
    vHigh.x = pPoint->x;
    vHigh.y = pPoint->y;
    vHigh.z = pPoint->z + 1000.0f;

    SVector3 vLow;
    vLow.x = pPoint->x;
    vLow.y = pPoint->y;
    vLow.z = pPoint->z - 1000.0f;

    CWalkmeshHitInfo localHit(-1, 1);
    localHit.Reset(-1, 1);
    localHit.m_nFlags = 0;

    CWalkmeshRoom* pResult = 0;
    if (pOutHit == 0) {
        pOutHit = &localHit;
    }

    for (int i = 0; i < m_nRoomCount; ++i) {
        if (m_pRooms[i].m_vMin.x <= pPoint->x && pPoint->x <= m_pRooms[i].m_vMax.x &&
            m_pRooms[i].m_vMin.y <= pPoint->y && pPoint->y <= m_pRooms[i].m_vMax.y &&
            &m_pRooms[i] != pIgnoreRoom) {
            if (m_pRooms[i].IntersectSegment(vHigh, vLow, pOutHit) != 0) {
                pResult = &m_pRooms[i];
                break;
            }
        }
    }

    return pResult;
}
