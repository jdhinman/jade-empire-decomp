// Function: je_game_006876a0
// Address:  0x006876a0 (664 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:34:37.245Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006876a0
/*
 * Notes:
 * CMGBomb::ComputeHitPoint casts a downward aiming ray from the minigame bomb's launching owner through the target point to the z = -5 plane, intersects it against all active minigame tile walkmeshes, and stores the closest impact position in m_vHitPoint.
 * 
 * Parameters & layout:
 * - this (CMGBomb*): holds CMGObject* m_pOwner at +0xE0, CVec3 m_vOrigin at +0x108, CVec3 m_vTarget at +0x114, CVec3 m_vHitPoint at +0x124, and float m_fAimOffsetY at +0x130.
 * - Global g_pMiniGame holds CMGTile* m_pTiles at +0x32C (stride 0x1B4) and int m_nTileCount at +0x330. Each CMGTile holds state tags at +0x30 and +0x44 and CWalkMesh* m_pWalkMesh at +0x34 (valid when m_nStateA != m_nStateB).
 * 
 * Algorithm & side effects:
 * - Constructs CWalkMeshHitResult hitResult(-1, 1), queries owner position into vRayStart, adds m_fAimOffsetY to vRayStart.y, normalizes vRayDir = vRayStart - m_vTarget, and computes vRayEnd = vRayDir * ((-5.0f - vRayStart.z) / vRayDir.z) + vRayStart.
 * - Loops over m_pTiles[0..m_nTileCount-1]; for each tile with non-null GetWalkMesh(), fetches its AABB via GetBoundingBox, broad-phase tests SegmentIntersectsBox, resets hitResult with m_nFlags = 0, calls UpdateBounds and IntersectSegment, and tracks the hit closest to m_vOrigin via VecLength.
 * - If no intersection is found (fBestDist == FLT_MAX), zeroes m_vHitPoint and logs "CMGBomb::ComputeHitPoint(): No intersection with walkmesh" at .\mgprojectile.cpp:761. Always raises m_vHitPoint.z by 0.5f before returning.
 * 
 * Codegen: hoisting pTiles = g_pMiniGame->m_pTiles and calling inline pTile->GetWalkMesh() twice matches the exact 0x70 stack frame, register coloring, and AABB zero-initialization schedule.
 */

#include "je_common.h"

struct CVec3 {
    float x, y, z;

    CVec3() {}
    CVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    void Normalize();

    __forceinline CVec3 operator-(const CVec3& rhs) const {
        return CVec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    __forceinline CVec3 operator+(const CVec3& rhs) const {
        return CVec3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    __forceinline CVec3 operator*(float s) const {
        return CVec3(x * s, y * s, s * z);
    }
};

extern "C" {
int SegmentIntersectsBox(const CVec3* pStart, const CVec3* pEnd, const CVec3* pBoxMin, const CVec3* pBoxMax);
float VecLength(const CVec3* pVec);
}

struct CExoDebug {
    void LogError(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CWalkMeshHitResult {
    int m_nFlags;          // +0x00
    uint32_t m_pad04[4];   // +0x04..+0x13
    CVec3 m_vHitPos;       // +0x14..+0x1F
    uint32_t m_pad20;      // +0x20..+0x23

    CWalkMeshHitResult(int nMask, int bFlag);
    void Reset(int nMask, int bFlag);
};

struct CWalkMesh {
    virtual void V00();
    virtual void V04();
    virtual void GetBoundingBox(CVec3* pMin, CVec3* pMax); // +0x08
    virtual void V0C();
    virtual void V10();
    virtual void UpdateBounds(CVec3* pMin, CVec3* pMax);   // +0x14
};

struct CMGTile {
    uint8_t m_pad00[0x30];
    int m_nStateA;         // +0x30
    CWalkMesh* m_pWalkMesh; // +0x34
    uint8_t m_pad38[0x0C];
    int m_nStateB;         // +0x44
    uint8_t m_pad48[0x16C];

    int IntersectSegment(CVec3 vStart, CVec3 vEnd, CWalkMeshHitResult* pResult);
    __forceinline CWalkMesh* GetWalkMesh() { return (m_nStateA != m_nStateB) ? m_pWalkMesh : 0; }
};

struct CMiniGameManager {
    uint8_t m_pad00[0x32C];
    CMGTile* m_pTiles;     // +0x32C
    int m_nTileCount;      // +0x330
};

extern CMiniGameManager* g_pMiniGame;

struct CMGObject {
    void GetPosition(CVec3* pOut);
};

struct CMGBomb {
    uint8_t m_pad00[0xE0];
    CMGObject* m_pOwner;   // +0xE0
    uint8_t m_padE4[0x24];
    CVec3 m_vOrigin;       // +0x108
    CVec3 m_vTarget;       // +0x114
    uint8_t m_pad120[0x04];
    CVec3 m_vHitPoint;     // +0x124
    float m_fAimOffsetY;   // +0x130

    void ComputeHitPoint();
};

void CMGBomb::ComputeHitPoint() {
    CWalkMeshHitResult hitResult(-1, 1);
    CVec3 vRayStart;
    m_pOwner->GetPosition(&vRayStart);
    vRayStart.y += m_fAimOffsetY;

    CVec3 vRayDir = vRayStart - m_vTarget;
    vRayDir.Normalize();

    float fBestDist = 3.4028234663852886e+38f;
    CVec3 vRayEnd = vRayDir * ((-5.0f - vRayStart.z) / vRayDir.z) + vRayStart;

    CMGTile* pTiles = g_pMiniGame->m_pTiles;
    for (int i = 0; i < g_pMiniGame->m_nTileCount; i++) {
        CMGTile* pTile = &pTiles[i];
        if (pTile->GetWalkMesh() != 0) {
            CVec3 vBoxMax(0.0f, 0.0f, 0.0f);
            CVec3 vBoxMin(0.0f, 0.0f, 0.0f);
            pTile->GetWalkMesh()->GetBoundingBox(&vBoxMin, &vBoxMax);
            if (SegmentIntersectsBox(&vRayStart, &vRayEnd, &vBoxMin, &vBoxMax)) {
                hitResult.Reset(-1, 1);
                hitResult.m_nFlags = 0;
                pTile->m_pWalkMesh->UpdateBounds(&vBoxMin, &vBoxMax);
                if (pTile->IntersectSegment(vRayStart, vRayEnd, &hitResult)) {
                    CVec3 vDiff = hitResult.m_vHitPos - m_vOrigin;
                    float fDist = VecLength(&vDiff);
                    if (fDist < fBestDist) {
                        fBestDist = fDist;
                        m_vHitPoint = hitResult.m_vHitPos;
                    }
                }
            }
        }
    }

    if (fBestDist == 3.4028234663852886e+38f) {
        m_vHitPoint.x = 0.0f;
        m_vHitPoint.y = 0.0f;
        m_vHitPoint.z = 0.0f;
        g_pExoBase->m_pDebug->LogError(0x2f9, ".\\mgprojectile.cpp", "CMGBomb::ComputeHitPoint(): No intersection with walkmesh");
    }

    m_vHitPoint.z += 0.5f;
}
