// Function: je_crt_00410360
// Address:  0x00410360 (848 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:40:11.879Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00410360
/*
 * Notes:
 * CArea::TestSafeLocationPoint (VA 0x00410360, 848 bytes, Engine_Runtime_CRT / AI pathing walkmesh subsystem) validates whether a candidate 3D world position vPos is a safe walkable location for an actor described by CPathInfo. ABI & Registers: __thiscall with CArea* this in ECX (saved in EBP), 9 stack dwords (ret 0x24): Vector3 vPos (+0x04..+0x0C), CPathInfo* pPathInfo (+0x10, kept in ESI), CRoom* pRoom (+0x14, kept in EDI), CWalkHitFilter* pFilter (+0x18), bCheckCreatures (+0x1C), bCheckPlaceables (+0x20), bCheckPathGrid (+0x24); local frame is 0x90 bytes; returns 1 if safe, 0 otherwise in EAX. Struct Layouts & Callees: CPathInfo holds m_fHeight (+0x38) and CGameObject* m_pObject (+0x48). CGameObject has virtuals AsPlaceableOrActor (+0x18), AsCreature (+0x28), GetRadius (+0xDC), and CObjectId m_idObject (+0x08, self-assignment-checked copy ctor). CWalkHitInfo (0x6C bytes) contains 6 zero-initialized Vector3 fields (+0x08..+0x4F), m_bEarlyOut (+0x58), m_fBestDist (+0x5C, FLT_MAX), and m_nMaterialMask (+0x60). Callees: CArea::GetRoom (0x0040f550), ComputeWalkMaterialMask (0x0040eda0), CRoom::NoNonWalkPolysOnRoom (0x00467de0), CArea::NoCreaturesOnLine (0x0040eef0), CWalkHitInfo::ClearOutput (0x0040f6e0), CArea::NoPlaceablesOnLine (0x0040fac0), CPlaceableOrActor::IsPathGridEnabled (0x004b8970), CClientExoApp::GetCurrentArea (0x004246d0 via g_pAppManager->+0xA0), and CPathGrid::GetCellIndex (0x00476b60 on area+0x1DC, rejecting cell == -1 or cell flags 0xFE/0xFF). Edge Cases: Rejects positions with vPos.z <= -9.0f immediately, defaults material mask to 6 when pFilter is null, and skips path-grid checks if creature->m_bUsePathGrid (+0x12DC) or IsPathGridEnabled() is false. MSVC .NET 2003 Codegen: Defining same-TU CArea::GetRoom (0x0040f550) earlier as __declspec(noinline) reading *pPos while calling an extern enables VC7.1 intra-TU mod/ref analysis to prove &vPos is read-only across GetRoom while still clobbering caller-saved EAX/ECX/EDX, producing the exact z-first cyclic copy schedule (eax=vPos.z, ecx=vPos.x, edx=vPos.y) for vStart/vEnd and matching all 218/218 instructions.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nID;

    CObjectId(const CObjectId& rhs) {
        if (this != &rhs) {
            m_nID = rhs.m_nID;
        }
    }
};

struct CCreatureObject {
    uint8_t m_pad00[0x12DC];
    int m_bUsePathGrid; // +0x12DC
};

struct CPlaceableOrActor {
    int IsPathGridEnabled();
};

struct CGameObject {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual CPlaceableOrActor* AsPlaceableOrActor() = 0; // +0x18
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual CCreatureObject* AsCreature() = 0;           // +0x28
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc7C() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc84() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc8C() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc94() = 0;
    virtual void VFunc98() = 0;
    virtual void VFunc9C() = 0;
    virtual void VFuncA0() = 0;
    virtual void VFuncA4() = 0;
    virtual void VFuncA8() = 0;
    virtual void VFuncAC() = 0;
    virtual void VFuncB0() = 0;
    virtual void VFuncB4() = 0;
    virtual void VFuncB8() = 0;
    virtual void VFuncBC() = 0;
    virtual void VFuncC0() = 0;
    virtual void VFuncC4() = 0;
    virtual void VFuncC8() = 0;
    virtual void VFuncCC() = 0;
    virtual void VFuncD0() = 0;
    virtual void VFuncD4() = 0;
    virtual void VFuncD8() = 0;
    virtual float GetRadius() = 0;                       // +0xDC

    uint8_t m_pad04[0x04];
    CObjectId m_idObject;                                // +0x08
};

struct CPathInfo {
    uint8_t m_pad00[0x38];
    float m_fHeight;        // +0x38
    uint8_t m_pad3C[0x0C];
    CGameObject* m_pObject; // +0x48
};

struct CWalkHitFilter {
    uint8_t m_pad00[0x60];
    uint32_t m_nFilterType; // +0x60

    uint32_t GetFilterType() { return m_nFilterType; }
};

struct SInitVec3 {
    float x, y, z;
    SInitVec3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CWalkHitInfo {
    int m_nHitType;      // +0x00
    int m_nTriangle;     // +0x04
    SInitVec3 m_v0;      // +0x08
    SInitVec3 m_v1;      // +0x14
    SInitVec3 m_v2;      // +0x20
    SInitVec3 m_v3;      // +0x2C
    SInitVec3 m_v4;      // +0x38
    SInitVec3 m_v5;      // +0x44
    int m_nObjectId;     // +0x50
    int m_nFlags54;      // +0x54
    int m_bEarlyOut;     // +0x58
    float m_fBestDist;   // +0x5C
    int m_nMaterialMask; // +0x60
    int m_nField64;      // +0x64
    int m_nField68;      // +0x68 (total = 0x6C)

    __forceinline CWalkHitInfo() {
        m_nHitType = 0;
        m_nTriangle = -1;
        m_nObjectId = -1;
        m_nFlags54 = 0;
        m_bEarlyOut = 0;
        m_fBestDist = 3.402823466e+38f;
        m_nMaterialMask = -1;
        m_nField64 = 0;
        m_nField68 = 0;
    }

    void ClearOutput();
};

struct CRoom {
    int NoNonWalkPolysOnRoom(Vector3* pStart, Vector3* pEnd, float* pMinZ, float* pMaxZ, float* pRadius, CWalkHitInfo* pHitInfo);
};

struct CPathGrid {
    uint8_t m_pad00[0x14];
    uint8_t* m_pCellFlags; // +0x14

    int GetCellIndex(float fX, float fY, int nArg);
};

struct CClientArea {
    uint8_t m_pad00[0x1DC];
    CPathGrid m_PathGrid; // +0x1DC

    CPathGrid* GetPathGrid() { return &m_PathGrid; }
};

struct CClientExoApp {
    CClientArea* GetCurrentArea();
};

struct CAppManager {
    uint8_t m_pad00[0xA0];
    CClientExoApp* m_pClientExoApp; // +0xA0
};

extern CAppManager* g_pAppManager;
extern "C" int ComputeWalkMaterialMask(uint32_t nFilterType);
extern CRoom* LookupAreaRoomAtCoords(float fX, float fY, float fZ, int nHitInfo, int nHintRoom);

struct CArea {
    CRoom* GetRoom(Vector3* pPos, int nHitInfo, int nHintRoom);
    int NoCreaturesOnLine(Vector3* pStart, Vector3* pEnd, CPathInfo* pPathInfo, CObjectId idIgnore, int bFlag, int nArg5, int nArg6, int nArg7, int nArg8);
    int NoPlaceablesOnLine(Vector3* pStart, Vector3* pEnd, float fRadius, CWalkHitInfo* pHitInfo, int nArg, CObjectId idIgnore);
    int TestSafeLocationPoint(Vector3 vPos, CPathInfo* pPathInfo, CRoom* pRoom, CWalkHitFilter* pFilter, int bCheckCreatures, int bCheckPlaceables, int bCheckPathGrid);
};

__declspec(noinline) CRoom* CArea::GetRoom(Vector3* pPos, int nHitInfo, int nHintRoom) {
    return LookupAreaRoomAtCoords(pPos->x, pPos->y, pPos->z, nHitInfo, nHintRoom);
}

int CArea::TestSafeLocationPoint(Vector3 vPos, CPathInfo* pPathInfo, CRoom* pRoom, CWalkHitFilter* pFilter, int bCheckCreatures, int bCheckPlaceables, int bCheckPathGrid) {
    float fRadius = pPathInfo->m_pObject->GetRadius();
    float fMinZ = vPos.z - 0.1f;
    Vector3 vStart = vPos;
    Vector3 vEnd = vPos;
    float fHeight = pPathInfo->m_fHeight;
    float fMaxZ = fHeight + fMinZ + 0.1f;

    if (vPos.z <= -9.0f) {
        return 0;
    }

    if (pRoom == 0) {
        pRoom = GetRoom(&vPos, 0, 0);
        if (pRoom == 0) {
            return 0;
        }
    }

    CWalkHitInfo hitInfo;
    if (pFilter != 0) {
        hitInfo.m_nMaterialMask = ComputeWalkMaterialMask(pFilter->GetFilterType());
    } else {
        hitInfo.m_nMaterialMask = 6;
    }
    hitInfo.m_bEarlyOut = 1;

    if (!pRoom->NoNonWalkPolysOnRoom(&vStart, &vEnd, &fMinZ, &fMaxZ, &fRadius, &hitInfo)) {
        return 0;
    }

    if (bCheckCreatures != 0) {
        if (!NoCreaturesOnLine(&vStart, &vEnd, pPathInfo, pPathInfo->m_pObject->m_idObject, 1, 0, 0, 0, 0)) {
            return 0;
        }
    }

    hitInfo.ClearOutput();
    if (pFilter != 0) {
        hitInfo.m_nMaterialMask = ComputeWalkMaterialMask(pFilter->GetFilterType());
    } else {
        hitInfo.m_nMaterialMask = 6;
    }
    hitInfo.m_bEarlyOut = 1;

    if (bCheckPlaceables != 0) {
        if (!NoPlaceablesOnLine(&vStart, &vEnd, fRadius, &hitInfo, 0, pPathInfo->m_pObject->m_idObject)) {
            return 0;
        }
    }

    if (bCheckPathGrid != 0) {
        if (pPathInfo->m_pObject->AsCreature() == 0 || pPathInfo->m_pObject->AsCreature()->m_bUsePathGrid != 0) {
            if (pPathInfo->m_pObject->AsPlaceableOrActor() == 0 || pPathInfo->m_pObject->AsPlaceableOrActor()->IsPathGridEnabled() != 0) {
                CPathGrid* pGrid = g_pAppManager->m_pClientExoApp->GetCurrentArea()->GetPathGrid();
                if (pGrid != 0) {
                    int nCell = pGrid->GetCellIndex(vPos.x, vPos.y, 0);
                    if (nCell == -1) {
                        return 0;
                    }
                    uint8_t nFlag = pGrid->m_pCellFlags[nCell];
                    if (nFlag == 0xFE || nFlag == 0xFF) {
                        return 0;
                    }
                }
            }
        }
    }

    return 1;
}
