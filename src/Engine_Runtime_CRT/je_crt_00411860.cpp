// Function: je_crt_00411860
// Address:  0x00411860 (922 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:58:25.190Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00411860
/*
 * Notes:
 * CPathfinder::FindNearestValidSpotInDirection searches for a valid walkable position for pCreature along a forward cone/fan centered on vOrigin in direction vDir up to distance fMaxDist, falling back to FindNearestValidSpotRadial if no spot in the fan succeeds.
 * 
 * Parameters & Struct Offsets:
 * - vOrigin (GameVec3, by value): starting world position; vDir (GameVec3, by value): desired offset/direction vector.
 * - fMaxDist (float): maximum forward search distance; pCreature (CCreatureObject* with CCollisionVolume* m_pCollision at +0x48, virtual GetRadius at vtable +0xdc).
 * - fStepScale (float): forwarded to FindNearestValidSpotRadial fallback; pOutPos (GameVec3*): receives valid position on success.
 * - nFlag1..nFlag4 (int): validation flags forwarded to TestSpotValid and FindNearestValidSpotRadial.
 * 
 * Algorithm & Side Effects:
 * - Reads step size fStep = pCreature->m_pCollision->GetRadius().
 * - First tests the direct target vTest = vOrigin + vDir via FindWalkMeshAtPos(&vTest, 0, 0), GetHeightAt(vTest, 0, 0), and TestSpotValid == 1.
 * - Normalizes the 2D XY projection (vDir.x, vDir.y, 0.0f) via VectorNormalize to form unit forward vector vFwd and perpendicular right vector vPerp = (vFwd.y, -vFwd.x, 0.0f).
 * - Iterates fDist from fStep while fDist < fMaxDist in increments of fStep, computing nHalf = (int)((fDist + 0.01) / fStep) and sweeping lateral integer steps nLat from -nHalf to +nHalf across vOrigin + vFwd * (float)nHalf + vPerp * (float)nLat, returning 1 on the first valid walkmesh hit.
 * - Falls back to FindNearestValidSpotRadial when the directional fan finds no valid position.
 * 
 * Codegen Notes:
 * - Defining same-TU CPathfinder::FindWalkMeshAtPos as __declspec(noinline) calling an external helper by value lets MSVC 7.1 /O2 prove &vTest is read-only and non-escaping while properly clobbering eax/ecx/edx, keeping vTest.x/y in ebx/ebp across all calls and sharing the single *pOutPos return epilogue.
 * - Splitting GameVec3 vTest; vTest = vOrigin + vDir; plus /G7 inline fnstcw/fldcw/fistp QWORD PTR conversion matches all 247 instructions and the exact 0x6c frame.
 */

#include "je_common.h"

struct GameVec3 {
    float x, y, z;

    inline GameVec3() {}
    inline GameVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    inline GameVec3 operator+(const GameVec3& rhs) const {
        return GameVec3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    inline GameVec3 operator*(float f) const {
        return GameVec3(x * f, y * f, z * f);
    }
};

extern "C" GameVec3 __cdecl VectorNormalize(const GameVec3& v);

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

extern CWalkMesh* g_pActiveWalkMesh;

class CPathfinder {
public:
    __declspec(noinline) CWalkMesh* FindWalkMeshAtPos(const GameVec3* pPos, int bFlag1, int bFlag2);
    int TestSpotValid(GameVec3 vPos, CCreatureObject* pCreature, CWalkMesh* pWalkMesh, int nFlag1, int nFlag2, int nFlag3, int nFlag4);
    int FindNearestValidSpotRadial(GameVec3 vOrigin, float fMaxDist, CCreatureObject* pCreature, float fStepScale, GameVec3* pOutPos, int nFlag1, int nFlag2, int nFlag3, int nFlag4);
    int FindNearestValidSpotInDirection(GameVec3 vOrigin, GameVec3 vDir, float fMaxDist, CCreatureObject* pCreature, float fStepScale, GameVec3* pOutPos, int nFlag1, int nFlag2, int nFlag3, int nFlag4);
};

extern CWalkMesh* __cdecl WalkMeshQueryStub(float x, float y, float z, int b1, int b2);

__declspec(noinline) CWalkMesh* CPathfinder::FindWalkMeshAtPos(const GameVec3* pPos, int bFlag1, int bFlag2) {
    return WalkMeshQueryStub(pPos->x, pPos->y, pPos->z, bFlag1, bFlag2);
}

int CPathfinder::FindNearestValidSpotInDirection(GameVec3 vOrigin, GameVec3 vDir, float fMaxDist, CCreatureObject* pCreature, float fStepScale, GameVec3* pOutPos, int nFlag1, int nFlag2, int nFlag3, int nFlag4) {
    float fStep = pCreature->m_pCollision->GetRadius();

    GameVec3 vTest;
    vTest = vOrigin + vDir;
    CWalkMesh* pTile = FindWalkMeshAtPos(&vTest, 0, 0);
    if (pTile != 0) {
        vTest.z = pTile->GetHeightAt(vTest, 0, 0);
        if (TestSpotValid(vTest, pCreature, pTile, nFlag1, nFlag2, nFlag3, nFlag4) == 1) {
            *pOutPos = vTest;
            return 1;
        }
    }

    GameVec3 vFwd = VectorNormalize(GameVec3(vDir.x, vDir.y, 0.0f));
    GameVec3 vPerp(vFwd.y, -vFwd.x, 0.0f);

    for (float fDist = fStep; fDist < fMaxDist; fDist += fStep) {
        int nHalf = (int)((fDist + 0.01) / fStep);
        for (int nLat = -nHalf; nLat <= nHalf; ++nLat) {
            vTest = vOrigin + vFwd * (float)nHalf + vPerp * (float)nLat;
            CWalkMesh* pWalkMesh = FindWalkMeshAtPos(&vTest, 0, 0);
            if (pWalkMesh != 0) {
                vTest.z = pWalkMesh->GetHeightAt(vTest, 0, 0);
                if (TestSpotValid(vTest, pCreature, pWalkMesh, nFlag1, nFlag2, nFlag3, nFlag4) == 1) {
                    *pOutPos = vTest;
                    return 1;
                }
            }
        }
    }

    return FindNearestValidSpotRadial(vOrigin, fMaxDist, pCreature, fStepScale, pOutPos, nFlag1, nFlag2, nFlag3, nFlag4);
}
