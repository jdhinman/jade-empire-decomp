// Function: je_ai_004770d0
// Address:  0x004770d0 (352 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:29:28.733Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004770d0
/*
 * Notes:
 * CGridPathfinder::BeginSearch (AI_Pathing_WalkMesh.cpp, 0x004770d0, 352 bytes) initializes a new grid-based A* pathfinding query on a walkmesh cell grid.
 * 
 * Parameters (thiscall, ret 0x1c):
 * - nStartCell (uint32_t): Starting grid cell index (0xFFFFFFFF indicates invalid/off-grid).
 * - nGoalCell (uint32_t): Destination grid cell index (0xFFFFFFFF indicates invalid/off-grid).
 * - pGoalPos (SVector3*): World-space destination position; its Z coordinate is updated in place to the area ground height.
 * - nGoalRadius (uint32_t): Goal tolerance radius stored into SPathSearchState::m_nGoalRadius (+0x20).
 * - pState (SPathSearchState*): Per-search state structure (m_pOpenList +0x00, m_nStartCell +0x0C, m_nGoalCell +0x10, m_vGoalPos +0x14, m_nGoalRadius +0x20, m_bInitialized +0x24, m_nExpandedNodes +0x28, m_bActive +0x2C, m_nMaxSteps +0x30, m_nSearchFlags +0x34).
 * - nMaxSteps (int): Step budget copied to m_nMaxSteps.
 * - nSearchFlags (int): Search bitmask copied to m_nSearchFlags.
 * 
 * Algorithm and side effects:
 * 1. Clears any previous search via ClearSearch() and resets pState via ResetState(pState), then populates start/goal cells, step budget, flags, m_nExpandedNodes = 0, and m_bActive = 1.
 * 2. Returns 0 early if either nStartCell or nGoalCell is 0xFFFFFFFF.
 * 3. Pops a root SPathNode from CPathNodePool::m_pFreeList (+0x08), increments m_nAllocatedCount (+0x0C), zeroes m_nG (+0x00), computes the 16-bit Manhattan heuristic m_nH (+0x02) using CPathGrid::m_nCols (+0x0C) with unsigned division/modulo, records m_nCellId = nStartCell (+0x0C), pushes the node onto m_pOpenList with flag 0, and marks m_bInitialized = 1.
 * 4. Queries g_pAppManager->m_pClient->GetCurrentArea()->GetGroundHeight(*pGoalPos, 0, 0) to snap pGoalPos->z to terrain, then copies *pGoalPos and nGoalRadius into pState.
 * 5. Checks the client obstacle tracker at CClientExoApp+0x34 (m_nStaticCount +0x04, m_nDynamicCount +0x08). Computes nNeeded = (m_nDynamicCount + m_nStaticCount) * 7; if nNeeded exceeds m_nObstacleCapacity (+0x0C), deletes and reallocates m_pObstacleBuffer (+0x08) as an array of 8-byte SObstacleSlot entries and updates capacity. Returns 1 on success.
 * 
 * Compiler codegen notes:
 * Inlining CPathGrid::ComputeHeuristic with nDx += nDy before narrowing to uint16_t reproduces the exact unsigned div/mod pairing and branchless abs register schedule under MSVC 7.1 /O2. Caching CClientExoApp* pClient before GetCurrentArea() matches the exact push ordering and scratch register allocation around GetGroundHeight.
 */

struct SVector3 {
    float x;
    float y;
    float z;
};

struct SPathNode {
    uint16_t m_nG;       // +0x00
    uint16_t m_nH;       // +0x02
    uint32_t m_pad04;
    SPathNode* m_pNext;  // +0x08
    uint32_t m_nCellId;  // +0x0C
};

class CPathNodePool {
public:
    uint32_t m_pad00[2];
    SPathNode* m_pFreeList; // +0x08
    int m_nAllocatedCount;  // +0x0C

    SPathNode* AllocateNode()
    {
        SPathNode* pNode = 0;
        if (m_pFreeList != 0) {
            pNode = m_pFreeList;
            m_pFreeList = pNode->m_pNext;
            pNode->m_pNext = 0;
            ++m_nAllocatedCount;
        }
        return pNode;
    }
};

class CPathGrid {
public:
    uint32_t m_pad00[3];
    uint32_t m_nCols; // +0x0C

    uint16_t ComputeHeuristic(uint32_t nA, uint32_t nB) const
    {
        int nAx = (int)(nA % m_nCols);
        int nAy = (int)(nA / m_nCols);
        int nBx = (int)(nB % m_nCols);
        int nBy = (int)(nB / m_nCols);
        int nDx = nAx - nBx;
        if (nDx < 0) nDx = -nDx;
        int nDy = nAy - nBy;
        if (nDy < 0) nDy = -nDy;
        nDx += nDy;
        return (uint16_t)nDx;
    }
};

class CPathOpenList {
public:
    void InsertNode(SPathNode* pNode, int nFlag);
};

struct SPathSearchState {
    CPathOpenList* m_pOpenList; // +0x00
    uint32_t m_pad04[2];
    uint32_t m_nStartCell;      // +0x0C
    uint32_t m_nGoalCell;       // +0x10
    SVector3 m_vGoalPos;        // +0x14
    uint32_t m_nGoalRadius;     // +0x20
    uint8_t m_bInitialized;     // +0x24
    uint8_t m_pad25;
    uint16_t m_pad26;
    int m_nExpandedNodes;       // +0x28
    int m_bActive;              // +0x2C
    int m_nMaxSteps;            // +0x30
    int m_nSearchFlags;         // +0x34
};

struct SObstacleSlot {
    uint32_t m_nA;
    uint32_t m_nB;
};

struct SObstacleTracker {
    uint32_t m_pad00;
    int m_nStaticCount;  // +0x04
    int m_nDynamicCount; // +0x08
};

class CGameArea {
public:
    float GetGroundHeight(SVector3 vPos, int nFlag1, int nFlag2);
};

class CClientExoApp {
public:
    uint32_t m_pad00[0x34 / 4];
    SObstacleTracker m_obstacles; // +0x34

    CGameArea* GetCurrentArea();
};

class CAppManager {
public:
    uint32_t m_pad00[0xA0 / 4];
    CClientExoApp* m_pClient; // +0xA0
};

extern CAppManager* g_pAppManager;

class CGridPathfinder {
public:
    CPathNodePool* m_pNodePool;       // +0x00
    CPathGrid* m_pGrid;               // +0x04
    SObstacleSlot* m_pObstacleBuffer; // +0x08
    int m_nObstacleCapacity;          // +0x0C

    void ClearSearch();
    void ResetState(SPathSearchState* pState);
    int BeginSearch(uint32_t nStartCell, uint32_t nGoalCell, SVector3* pGoalPos, uint32_t nGoalRadius, SPathSearchState* pState, int nMaxSteps, int nSearchFlags);
};

int CGridPathfinder::BeginSearch(uint32_t nStartCell, uint32_t nGoalCell, SVector3* pGoalPos, uint32_t nGoalRadius, SPathSearchState* pState, int nMaxSteps, int nSearchFlags)
{
    ClearSearch();
    ResetState(pState);

    pState->m_nStartCell = nStartCell;
    pState->m_nGoalCell = nGoalCell;
    pState->m_nMaxSteps = nMaxSteps;
    pState->m_nSearchFlags = nSearchFlags;
    pState->m_nExpandedNodes = 0;
    pState->m_bActive = 1;

    if (nStartCell == 0xFFFFFFFF || nGoalCell == 0xFFFFFFFF) {
        return 0;
    }

    SPathNode* pNode = m_pNodePool->AllocateNode();
    pNode->m_nG = 0;
    pNode->m_nH = m_pGrid->ComputeHeuristic(nStartCell, nGoalCell);
    pNode->m_nCellId = nStartCell;
    pState->m_pOpenList->InsertNode(pNode, 0);
    pState->m_bInitialized = 1;

    CClientExoApp* pClient = g_pAppManager->m_pClient;
    pGoalPos->z = pClient->GetCurrentArea()->GetGroundHeight(*pGoalPos, 0, 0);
    pState->m_vGoalPos = *pGoalPos;
    pState->m_nGoalRadius = nGoalRadius;

    SObstacleTracker* pObstacles = &g_pAppManager->m_pClient->m_obstacles;
    if (pObstacles != 0) {
        int nNeeded = (pObstacles->m_nDynamicCount + pObstacles->m_nStaticCount) * 7;
        if (nNeeded > m_nObstacleCapacity) {
            delete[] m_pObstacleBuffer;
            m_pObstacleBuffer = new SObstacleSlot[nNeeded];
            m_nObstacleCapacity = nNeeded;
        }
    }

    return 1;
}
