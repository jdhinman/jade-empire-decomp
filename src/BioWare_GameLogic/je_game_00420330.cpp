// Function: je_game_00420330
// Address:  0x00420330 (1023 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:01:02.970Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00420330
/*
 * Notes:
 * CCamera::CheckCameraCollision (sub_00420330, VA 0x00420330, 1,023 bytes, BioWare_GameLogic.cpp, called by sub_00420730) sweeps the camera ray from pFrom to pTo with radius m_fCameraRadius against active area doors and tile walkmeshes (primary tile plus adjacent tiles), writing the nearest hit position into *pOutHit and returning a collision type code in EAX (0 = clear/no area, 1 = walkmesh hit, 2 = door hit, 3 = legacy third collision category whose distance remains FLT_MAX). Calling convention: __thiscall with CCamera* this in ECX (saved in ESI), three pointer stack arguments (CVector* pFrom, CVector* pTo, CVector* pOutHit, callee-cleaned via ret 0xc), and a 0xb8-byte local stack frame holding the 0x6c-byte CWalkMeshHit record plus hit vectors and distances. Struct layouts & offsets: CCamera stores float m_fCameraRadius at +0xdc. CAppManager (g_pAppManager) holds CCampaign* m_pCampaign at +0xa0. CWalkMeshHit (size 0x6c) contains CVector m_vHitPos at +0x08, int m_nFlag58 at +0x58 (cleared to 0), and int m_nType at +0x60 (set to 2). Callees: CWalkMeshHit::CWalkMeshHit (0x0040f6e0), CCampaign::GetCurrentArea (0x004246d0), CArea::IntersectDoors (0x0040fac0, taking CObjectId g_oidInvalid by value via self-assignment-guarded copy ctor), CArea::GetTileWalkMesh (0x0040f550), CWalkMesh::GetAdjacentWalkMeshes (0x00467910), CWalkMesh::IntersectLine (0x00467de0, passed z-bounds [min(pFrom.z,pTo.z)-1.0f, max(pFrom.z,pTo.z)+1.0f]), and VectorLength (0x005c0960). Edge cases: Returns 0 if GetCurrentArea() is null or if neither doors nor walkmeshes report an intersection. When multiple walkmesh tiles hit, only the closest distance to pFrom is kept; final comparison picks the minimum of fDoorDist, fMaxDist (FLT_MAX), and fBestWalkDist. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen rationale: Using a single structured local int nResult = 0 assigned in if/else-if/else (2, 3, 1) with a single final return nResult allocates nResult to EBX (xor ebx,ebx at L2), which MSVC 7.1 then reuses across all 9 float 0.0f stores in vDoorHit/vOtherHit/vWalkHit, hoists xor ebp,ebp to L9 before CWalkMeshHit(), and emits the unmerged final !pArea epilogue (mov eax,ebx at L311) while tail-duplicating the 0/2/3/1 returns for a 100% (315/315, stack_delta=0) exact match.
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

extern float __cdecl VectorLength(const CVector& v);

struct CObjectId {
    unsigned int m_oid;

    CObjectId(const CObjectId& o) {
        if (this != &o) {
            m_oid = o.m_oid;
        }
    }
};

extern CObjectId g_oidInvalid;

struct CWalkMeshHit {
    int m_nField00;      // +0x00
    int m_nField04;      // +0x04
    CVector m_vHitPos;   // +0x08 (+0x08, +0x0c, +0x10)
    int m_nPad14[17];    // +0x14 .. +0x54
    int m_nFlag58;       // +0x58
    int m_nField5C;      // +0x5c
    int m_nType;         // +0x60
    int m_nField64;      // +0x64
    int m_nField68;      // +0x68

    CWalkMeshHit();
};

struct CWalkMesh {
    CWalkMesh** GetAdjacentWalkMeshes(CVector* pFrom, CVector* pTo);
    int IntersectLine(CVector* pFrom, CVector* pTo, float* pMinZ, float* pMaxZ, float* pRadius, CWalkMeshHit* pHit);
};

struct CArea {
    int IntersectDoors(CVector* pFrom, CVector* pTo, float fRadius, CWalkMeshHit* pHit, int bFlag, CObjectId oidIgnore);
    CWalkMesh* GetTileWalkMesh(CVector* pPos, int a2, int a3);
};

struct CCampaign {
    CArea* GetCurrentArea();
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CCampaign* m_pCampaign; // +0xa0
};

extern CAppManager* g_pAppManager;

struct CCamera {
    unsigned char m_pad00[0xdc];
    float m_fCameraRadius; // +0xdc

    int CheckCameraCollision(CVector* pFrom, CVector* pTo, CVector* pOutHit);
};

int CCamera::CheckCameraCollision(CVector* pFrom, CVector* pTo, CVector* pOutHit)
{
    int nResult = 0;
    const float fMaxDist = 3.402823466e+38f;
    int bDoorClear = 1;
    CVector vDoorHit(0.0f, 0.0f, 0.0f);
    float fDoorDist = fMaxDist;

    CVector vOtherHit(0.0f, 0.0f, 0.0f);

    int bWalkClear = 1;
    CVector vWalkHit(0.0f, 0.0f, 0.0f);
    float fBestWalkDist = fMaxDist;

    CWalkMeshHit hit;
    hit.m_nType = 2;
    hit.m_nFlag58 = 0;

    CArea* pArea = g_pAppManager->m_pCampaign->GetCurrentArea();
    if (pArea) {
    if (pArea->IntersectDoors(pFrom, pTo, m_fCameraRadius, &hit, 0, g_oidInvalid) == 0) {
        bDoorClear = 0;
        vDoorHit = hit.m_vHitPos;
    }

    CWalkMesh* pWalkMesh = pArea->GetTileWalkMesh(pFrom, 0, 0);
    if (pWalkMesh) {
        CWalkMesh** ppAdj = pWalkMesh->GetAdjacentWalkMeshes(pFrom, pTo);

        {
            float fMaxZ = ((pFrom->z > pTo->z) ? pFrom->z : pTo->z) + 1.0f;
            float fMinZ = ((pFrom->z < pTo->z) ? pFrom->z : pTo->z) - 1.0f;
            if (pWalkMesh->IntersectLine(pFrom, pTo, &fMinZ, &fMaxZ, &m_fCameraRadius, &hit) == 0) {
            bWalkClear = 0;
            float fDist = VectorLength(CVector(pFrom->x - hit.m_vHitPos.x, pFrom->y - hit.m_vHitPos.y, pFrom->z - hit.m_vHitPos.z));
            if (fDist < fBestWalkDist) {
                fBestWalkDist = fDist;
                vWalkHit = hit.m_vHitPos;
            }
            }
        }

        if (ppAdj) {
            for (int i = 0; ppAdj[i] != 0; i++) {
                float fAdjMaxZ = ((pFrom->z > pTo->z) ? pFrom->z : pTo->z) + 1.0f;
                float fAdjMinZ = ((pFrom->z < pTo->z) ? pFrom->z : pTo->z) - 1.0f;
                if (ppAdj[i]->IntersectLine(pFrom, pTo, &fAdjMinZ, &fAdjMaxZ, &m_fCameraRadius, &hit) == 0) {
                    bWalkClear = 0;
                    float fDist = VectorLength(CVector(pFrom->x - hit.m_vHitPos.x, pFrom->y - hit.m_vHitPos.y, pFrom->z - hit.m_vHitPos.z));
                    if (fDist < fBestWalkDist) {
                        fBestWalkDist = fDist;
                        vWalkHit = hit.m_vHitPos;
                    }
                }
            }
        }
    }

    if (!bDoorClear || !bWalkClear) {
        if (!bDoorClear) {
            fDoorDist = VectorLength(CVector(pFrom->x - vDoorHit.x, pFrom->y - vDoorHit.y, pFrom->z - vDoorHit.z));
        }
        if (!bWalkClear) {
            fBestWalkDist = VectorLength(CVector(pFrom->x - vWalkHit.x, pFrom->y - vWalkHit.y, pFrom->z - vWalkHit.z));
        }

        if (fDoorDist < fMaxDist && fDoorDist < fBestWalkDist) {
            *pOutHit = vDoorHit;
            nResult = 2;
        } else if (fMaxDist < fDoorDist && fMaxDist < fBestWalkDist) {
            *pOutHit = vOtherHit;
            nResult = 3;
        } else {
            *pOutHit = vWalkHit;
            nResult = 1;
        }
    }
    }
    return nResult;
}
