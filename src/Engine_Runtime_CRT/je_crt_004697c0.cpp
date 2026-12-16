// Function: je_crt_004697c0
// Address:  0x004697c0 (1338 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:37:29.438Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004697c0
/*
 * Notes:
 * Subsystem & Purpose: CRoomSurfaceMesh::FindTriangle (VA 0x004697c0, 1,338 bytes, 359 instructions, Engine_Runtime_CRT.cpp / Aurora walkmesh & collision subsystem) locates the walkmesh triangle index containing a 3D world position by casting a vertical ray (z = +1000.0f down to -1000.0f) in local room-mesh space, optionally retrying with a 0.001-unit nudge along a normalized direction vector on miss, and then scanning walkable placeable collision meshes (CCollisionMesh) in the current area to return a higher placeable surface when one overlaps the point.
 * 
 * Calling Convention & Registers: Standard MSVC __thiscall taking CRoomSurfaceMesh* this in ECX (preserved in ESI) and 8 stack dwords (0x20 bytes, cleaned via ret 0x20): const Vector& pWorldPos ([esp+0x90]), BOOL bIncludeWalkable ([esp+0x94], cached in EBP), BOOL bIncludeNonWalkable ([esp+0x98]), Vector vDirection (12 bytes at [esp+0x9c..0xa4]), CCollisionMesh** ppOutWalkMesh ([esp+0xa8]), and RequirementListCombinationType nUnused ([esp+0xac]). Uses a 0x80-byte local stack frame; returns int triangle ID in EAX (-1 on miss).
 * 
 * Key Struct Layouts & Callees: CRoomSurfaceMesh (derived from CCollisionMesh) has virtual IsFaceWalkable(int) at vtable +0x64, virtual WorldToLocal(const Vector*) at vtable +0x78, m_uWalkableMask at +0x90, and m_uNonWalkableMask at +0x9c. Calls RayCast (0x00469400), NormalizeVector (0x005c0b50), Vector::operator*= (0x005c0c90), CAreaManager::GetCurrentArea (0x004246d0), CPlaceableRayResult::CPlaceableRayResult (0x0040f6e0, static local guarded by one-time init bit), CArea::GetFirstObject/GetNextObject (0x004ad810/0x004ad850, object type 9 = placeables), CPlaceable::AsPlaceable (+0x3c), CPlaceable::IsWalkable (+0x94), and CPlaceableWalkMesh (+0x290) GetWorldBounds (0x00402fb0), GetInnerMesh (0x00402db0), and RayTest (0x00402f80, radius 0.5f).
 * 
 * Edge Cases & MSVC .NET 2003 Codegen: When both bIncludeWalkable and bIncludeNonWalkable are 0, tests all surfaces (m_bUseAllSurfaces=1, m_nRayMode=5); otherwise builds uMask from m_uWalkableMask/m_uNonWalkableMask and sets m_nRayMode to 0 (walkable) or 3 (non-walkable). Placeable AABBs are padded +/-1.0f in Z; if a room triangle was already hit, a placeable hit replaces it only if s_rayResult.m_fHitZ > hitInfo.m_vHitPos.z and IsFaceWalkable succeeds. Under cl.exe 13.10 (/O2 /Oi /Oy /EHsc), marking CPlaceableRayResult() throw() suppresses SEH, initializing uMask=0 before if (bIncludeWalkable) emits the exact cmp ebp,ebx; je at L64..L65, and assigning nFaceID = hitInfo.m_nFaceID inside both branches of the retry if/else breaks the 1-use graph-coloring tie so nFaceID takes EDI and bIncludeWalkable takes EBP, matching all 359/359 instructions (1,338 bytes, stack_delta=0).
 */

typedef int BOOL;

struct CVector {
    float x;
    float y;
    float z;

    CVector& operator+=(const CVector& rhs) {
        x = rhs.x + x;
        y = rhs.y + y;
        z = rhs.z + z;
        return *this;
    }

    CVector& operator*=(float fScale);
};

extern "C" void NormalizeVector(CVector* pOut, const CVector* pIn);

struct CWalkMeshHitInfo {
    unsigned int m_uSurfaceMask; // +0x00
    BOOL m_bUseAllSurfaces;      // +0x04
    int m_nField08;              // +0x08
    int m_nField0C;              // +0x0c
    int m_nFaceID;               // +0x10
    CVector m_vHitPos;           // +0x14
    int m_nField20;              // +0x20
};

struct CPlaceableRayResult {
    int m_nField00;             // +0x00
    int m_nFaceID;              // +0x04
    float m_fHitX;              // +0x08
    float m_fHitY;              // +0x0c
    float m_fHitZ;              // +0x10
    unsigned char m_pad14[0x4c];
    int m_nRayMode;             // +0x60
    unsigned char m_pad64[0x08];

    CPlaceableRayResult() throw();
};

class CWalkMesh {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual BOOL IsFaceWalkable(int nFaceID);                  // +0x64
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual CVector WorldToLocal(const CVector* pWorldPos);    // +0x78

    unsigned char m_pad04[0x8c];
    unsigned int m_uWalkableMask;    // +0x90
    unsigned char m_pad94[0x08];
    unsigned int m_uNonWalkableMask; // +0x9c

    void RayCast(CVector vStart, CVector vEnd, CWalkMeshHitInfo* pHitInfo);

    int FindContainingFace(
        const CVector* pWorldPos,
        BOOL bIncludeWalkable,
        BOOL bIncludeNonWalkable,
        CVector vDirection,
        CWalkMesh** ppOutWalkMesh,
        int nUnused);
};

struct CPlaceableWalkMesh {
    CWalkMesh* GetInnerMesh();
    BOOL RayTest(
        CVector* pvStart,
        CVector* pvEnd,
        CVector* pvOffset,
        CVector* pvBoxMax,
        float* pfRadius,
        CPlaceableRayResult* pResult);
    BOOL GetWorldBounds(CVector* pvMin, CVector* pvMax);
};

class CPlaceable {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual BOOL IsWalkable(); // +0x94

    unsigned char m_pad04[0x28c];
    CPlaceableWalkMesh* m_pWalkMesh; // +0x290
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual CPlaceable* AsPlaceable(); // +0x3c
};

struct CArea {
    CGameObject* GetFirstObject(int nObjType, int* pIter);
    CGameObject* GetNextObject(int nObjType, int* pIter);
};

struct CAreaManager {
    CArea* GetCurrentArea();
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CAreaManager* m_pAreaMgr; // +0xa0
    __forceinline CAreaManager* GetAreaMgr() { return m_pAreaMgr; }
};

extern CAppManager* g_pAppManager;

int CWalkMesh::FindContainingFace(
    const CVector* pWorldPos,
    BOOL bIncludeWalkable,
    BOOL bIncludeNonWalkable,
    CVector vDirection,
    CWalkMesh** ppOutWalkMesh,
    int nUnused)
{
    CWalkMeshHitInfo hitInfo;
    CVector vLocal = WorldToLocal(pWorldPos);
    CVector vRayStart;
    vRayStart.x = vLocal.x;
    vRayStart.y = vLocal.y;
    vRayStart.z = 1000.0f;
    CVector vRayEnd;
    vRayEnd.x = vLocal.x;
    vRayEnd.y = vLocal.y;
    vRayEnd.z = -1000.0f;

    hitInfo.m_nFaceID = -1;
    hitInfo.m_bUseAllSurfaces = 1;
    hitInfo.m_nField08 = 0;
    hitInfo.m_nField0C = 0;
    hitInfo.m_nField20 = 0;
    {
    CVector vZero;
    vZero.x = 0.0f;
    vZero.y = 0.0f;
    vZero.z = 0.0f;
    hitInfo.m_vHitPos = vZero;
    }

    if (!bIncludeWalkable && !bIncludeNonWalkable) {
        hitInfo.m_uSurfaceMask = 0;
        RayCast(vRayStart, vRayEnd, &hitInfo);
    } else {
        unsigned int uMask = 0;
        if (bIncludeWalkable) {
            uMask = m_uWalkableMask;
        }
        if (bIncludeNonWalkable) {
            uMask |= m_uNonWalkableMask;
        }
        hitInfo.m_uSurfaceMask = uMask;
        hitInfo.m_bUseAllSurfaces = 0;
        RayCast(vRayStart, vRayEnd, &hitInfo);
    }

    int nFaceID = hitInfo.m_nFaceID;
    if (nFaceID == -1) {
        CVector vOffset;
        NormalizeVector(&vOffset, &vDirection);
        vOffset *= 0.001f;
        vRayStart.x = vOffset.x + vRayStart.x;
        vRayStart.y = vOffset.y + vRayStart.y;
        vRayStart.z = vOffset.z + vRayStart.z;
        vRayEnd.x = vOffset.x + vRayEnd.x;
        vRayEnd.y = vOffset.y + vRayEnd.y;
        vRayEnd.z = vOffset.z + vRayEnd.z;

        if (!bIncludeWalkable && !bIncludeNonWalkable) {
            RayCast(vRayStart, vRayEnd, &hitInfo);
            nFaceID = hitInfo.m_nFaceID;
        } else {
            RayCast(vRayStart, vRayEnd, &hitInfo);
            nFaceID = hitInfo.m_nFaceID;
        }
    }

    if (ppOutWalkMesh != 0 && g_pAppManager->GetAreaMgr()->GetCurrentArea() != 0) {
        CVector vBoxMin;
        vBoxMin.x = 0.0f; vBoxMin.y = 0.0f; vBoxMin.z = 0.0f;
        CVector vBoxMax;
        vBoxMax.x = 0.0f; vBoxMax.y = 0.0f; vBoxMax.z = 0.0f;
        static CPlaceableRayResult s_rayResult;
        bool bFound = false;
        *ppOutWalkMesh = 0;

        if (!bIncludeWalkable && !bIncludeNonWalkable) {
            s_rayResult.m_nRayMode = 5;
        } else if (bIncludeWalkable) {
            s_rayResult.m_nRayMode = 0;
        } else if (bIncludeNonWalkable) {
            s_rayResult.m_nRayMode = 3;
        }

        int nIter;
        CGameObject* pObj = g_pAppManager->GetAreaMgr()->GetCurrentArea()->GetFirstObject(9, &nIter);
        while (pObj != 0 && !bFound) {
            CPlaceable* pPlaceable = pObj->AsPlaceable();
            if (pPlaceable->IsWalkable() && pPlaceable->m_pWalkMesh != 0) {
                if (pPlaceable->m_pWalkMesh->GetWorldBounds(&vBoxMin, &vBoxMax)) {
                    vBoxMax.z += 1.0f;
                    vBoxMin.z -= 1.0f;
                    if (pWorldPos->x >= vBoxMin.x && pWorldPos->x <= vBoxMax.x &&
                        pWorldPos->y >= vBoxMin.y && pWorldPos->y <= vBoxMax.y &&
                        pWorldPos->z >= vBoxMin.z && pWorldPos->z <= vBoxMax.z) {
                        s_rayResult.m_nFaceID = -1;
                        vBoxMin = pPlaceable->m_pWalkMesh->GetInnerMesh()->WorldToLocal(&vBoxMin);
                        vBoxMax = pPlaceable->m_pWalkMesh->GetInnerMesh()->WorldToLocal(&vBoxMax);
                        float fRadius = 0.5f;
                        pPlaceable->m_pWalkMesh->RayTest(&vRayStart, &vRayEnd, &vBoxMin, &vBoxMax, &fRadius, &s_rayResult);
                        if (s_rayResult.m_nFaceID != -1) {
                            if (nFaceID != -1) {
                                if (s_rayResult.m_fHitZ > hitInfo.m_vHitPos.z &&
                                    pPlaceable->m_pWalkMesh->GetInnerMesh()->IsFaceWalkable(s_rayResult.m_nFaceID)) {
                                    *ppOutWalkMesh = pPlaceable->m_pWalkMesh->GetInnerMesh();
                                    nFaceID = s_rayResult.m_nFaceID;
                                    bFound = true;
                                }
                            } else {
                                nFaceID = s_rayResult.m_nFaceID;
                                *ppOutWalkMesh = pPlaceable->m_pWalkMesh->GetInnerMesh();
                                bFound = true;
                            }
                        }
                    }
                }
            }
            pObj = g_pAppManager->GetAreaMgr()->GetCurrentArea()->GetNextObject(9, &nIter);
        }
    }

    return nFaceID;
}
