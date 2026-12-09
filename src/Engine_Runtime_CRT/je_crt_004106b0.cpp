// Function: je_crt_004106b0
// Address:  0x004106b0 (951 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:56:38.732Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004106b0
/*
 * Notes:
 * CPathfinder::FindNearestValidSpotRadial searches for the closest valid walkable position around vOrigin within radius fMaxDist for pCreature, writing the result to *pOutPos and returning 1 on success or 0 if no valid spot is found.
 * 
 * Parameters & Struct Offsets:
 * - vOrigin (GameVec3, by value), fMaxDist (float), pCreature (CCreatureObject* with CCollisionVolume* m_pCollision at +0x48 and virtual GetRadius at vtable +0xdc), fStepScale (float, unused), pOutPos (GameVec3*), nFlag1..nFlag4 (int pass-through flags to TestSpotValid).
 * - CIntersectionInfo (0x24 bytes): constructed with (-1, 1); m_nHitCount (+0x00) cleared before query, m_fHitZ (+0x1c) provides resolved walkmesh elevation.
 * 
 * Algorithm & Side Effects:
 * - Queries creature step radius fStep = pCreature->m_pCollision->GetRadius().
 * - First tests vOrigin itself via FindWalkMeshAtPos(&vPos, &hitInfo, 0); if a walkmesh tile is found, sets vPos.z = hitInfo.m_fHitZ and validates with TestSpotValid.
 * - Otherwise expands a square search perimeter with fRadius from 1.0f while fRadius < fMaxDist in steps of fStep:
 *   1. Scans the top and bottom horizontal edges (fX from fMinX..fMaxX by fStep, fY at fMinY and fMaxY).
 *   2. Scans the left and right vertical edges excluding corners (fX at fMinX and fMaxX, fY from fMinY+fStep..fMaxY-fStep by fStep).
 * - For each candidate (fX, fY, 0.0f), queries FindWalkMeshAtPos(&vPos, 0, 0), resolves height via pWalkMesh->GetHeightAt(vPos, 0, 0), and returns 1 on the first TestSpotValid == 1 hit.
 * 
 * Codegen Notes:
 * - Defining same-TU CPathfinder::FindWalkMeshAtPos as __declspec(noinline) allows MSVC 7.1 /O2 intra-TU mod/ref analysis to prove &vPos is read-only and non-escaping, keeping vPos.x/y in edi/ebx across calls and keeping pCreature in ebp while fY reuses the dead pCreature stack slot (+0x18).
 * - Scalar int padding in CIntersectionInfo avoids triggering /GS stack cookies, matching all 286 instructions and the exact 0x4c stack frame.
 */

#include "je_common.h"

struct GameVec3 {
    float x, y, z;
};

class CCollisionVolume {
public:
    virtual void VFunc00() {}
    virtual void VFunc04() {}
    virtual void VFunc08() {}
    virtual void VFunc0C() {}
    virtual void VFunc10() {}
    virtual void VFunc14() {}
    virtual void VFunc18() {}
    virtual void VFunc1C() {}
    virtual void VFunc20() {}
    virtual void VFunc24() {}
    virtual void VFunc28() {}
    virtual void VFunc2C() {}
    virtual void VFunc30() {}
    virtual void VFunc34() {}
    virtual void VFunc38() {}
    virtual void VFunc3C() {}
    virtual void VFunc40() {}
    virtual void VFunc44() {}
    virtual void VFunc48() {}
    virtual void VFunc4C() {}
    virtual void VFunc50() {}
    virtual void VFunc54() {}
    virtual void VFunc58() {}
    virtual void VFunc5C() {}
    virtual void VFunc60() {}
    virtual void VFunc64() {}
    virtual void VFunc68() {}
    virtual void VFunc6C() {}
    virtual void VFunc70() {}
    virtual void VFunc74() {}
    virtual void VFunc78() {}
    virtual void VFunc7C() {}
    virtual void VFunc80() {}
    virtual void VFunc84() {}
    virtual void VFunc88() {}
    virtual void VFunc8C() {}
    virtual void VFunc90() {}
    virtual void VFunc94() {}
    virtual void VFunc98() {}
    virtual void VFunc9C() {}
    virtual void VFuncA0() {}
    virtual void VFuncA4() {}
    virtual void VFuncA8() {}
    virtual void VFuncAC() {}
    virtual void VFuncB0() {}
    virtual void VFuncB4() {}
    virtual void VFuncB8() {}
    virtual void VFuncBC() {}
    virtual void VFuncC0() {}
    virtual void VFuncC4() {}
    virtual void VFuncC8() {}
    virtual void VFuncCC() {}
    virtual void VFuncD0() {}
    virtual void VFuncD4() {}
    virtual void VFuncD8() {}
    virtual float GetRadius() { return 0.0f; }
};

class CCreatureObject {
public:
    uint8_t m_pad00[0x48];
    CCollisionVolume* m_pCollision;
};

class CWalkMesh {
public:
    float GetHeightAt(GameVec3 vPos, int bFlag1, int bFlag2);
};

class CIntersectionInfo {
public:
    int m_nHitCount;
    int m_nPad04;
    int m_nPad08;
    int m_nPad0c;
    int m_nPad10;
    int m_nPad14;
    int m_nPad18;
    float m_fHitZ;
    int m_nPad20;

    CIntersectionInfo(int nInitA, int nInitB);
};

extern CWalkMesh* g_pActiveWalkMesh;

class CPathfinder {
public:
    __declspec(noinline) CWalkMesh* FindWalkMeshAtPos(const GameVec3* pPos, CIntersectionInfo* pOutHit, int bFlag);
    int TestSpotValid(GameVec3 vPos, CCreatureObject* pCreature, CWalkMesh* pWalkMesh, int nFlag1, int nFlag2, int nFlag3, int nFlag4);
    int FindNearestValidSpotRadial(GameVec3 vOrigin, float fMaxDist, CCreatureObject* pCreature, float fStepScale, GameVec3* pOutPos, int nFlag1, int nFlag2, int nFlag3, int nFlag4);
};

__declspec(noinline) CWalkMesh* CPathfinder::FindWalkMeshAtPos(const GameVec3* pPos, CIntersectionInfo* pOutHit, int bFlag) {
    if (pPos->x > 0.0f && pOutHit != 0) {
        pOutHit->m_fHitZ = pPos->z;
    }
    return bFlag ? 0 : g_pActiveWalkMesh;
}

int CPathfinder::FindNearestValidSpotRadial(GameVec3 vOrigin, float fMaxDist, CCreatureObject* pCreature, float fStepScale, GameVec3* pOutPos, int nFlag1, int nFlag2, int nFlag3, int nFlag4) {
    float fStep = pCreature->m_pCollision->GetRadius();
    CIntersectionInfo hitInfo(-1, 1);

    hitInfo.m_nHitCount = 0;
    GameVec3 vPos = vOrigin;
    CWalkMesh* pTile = FindWalkMeshAtPos(&vPos, &hitInfo, 0);
    if (pTile != 0) {
        vPos.z = hitInfo.m_fHitZ;
        if (TestSpotValid(vPos, pCreature, pTile, nFlag1, nFlag2, nFlag3, nFlag4) == 1) {
            *pOutPos = vPos;
            return 1;
        }
    }

    for (float fRadius = 1.0f; fRadius < fMaxDist; fRadius += fStep) {
        float fMinX = vOrigin.x - fRadius;
        float fMaxX = vOrigin.x + fRadius;
        float fMinY = vOrigin.y - fRadius;
        float fMaxY = vOrigin.y + fRadius;

        float fX, fY;
        for (fX = fMinX; fX <= fMaxX; fX += fStep) {
            for (fY = fMinY; fY <= fMaxY; fY += (fMaxY - fMinY)) {
                vPos.x = fX;
                vPos.y = fY;
                vPos.z = 0.0f;
                CWalkMesh* pWalkMesh = FindWalkMeshAtPos(&vPos, 0, 0);
                if (pWalkMesh != 0) {
                    vPos.z = pWalkMesh->GetHeightAt(vPos, 0, 0);
                    if (TestSpotValid(vPos, pCreature, pWalkMesh, nFlag1, nFlag2, nFlag3, nFlag4) == 1) {
                        *pOutPos = vPos;
                        return 1;
                    }
                }
            }
        }

        for (fX = fMinX; fX <= fMaxX; fX += (fMaxX - fMinX)) {
            for (fY = fMinY + fStep; fY <= fMaxY - fStep; fY += fStep) {
                vPos.x = fX;
                vPos.y = fY;
                vPos.z = 0.0f;
                CWalkMesh* pWalkMesh = FindWalkMeshAtPos(&vPos, 0, 0);
                if (pWalkMesh != 0) {
                    vPos.z = pWalkMesh->GetHeightAt(vPos, 0, 0);
                    if (TestSpotValid(vPos, pCreature, pWalkMesh, nFlag1, nFlag2, nFlag3, nFlag4) == 1) {
                        *pOutPos = vPos;
                        return 1;
                    }
                }
            }
        }
    }

    return 0;
}
