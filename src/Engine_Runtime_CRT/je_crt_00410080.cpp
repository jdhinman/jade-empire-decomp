// Function: je_crt_00410080
// Address:  0x00410080 (724 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:04:47.135Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00410080
/*
 * Notes:
 * CCollisionManager::GetGroundHeight queries the highest valid walkmesh or placeable floor Z coordinate beneath a 3D world position, returning -9.0f if no surface is found.
 * 
 * Parameters and struct layout (__thiscall, 0xAC-byte frame, ret 0x14):
 * - this (ECX): CCollisionManager with SRoomTile array m_pRooms at +0x1C4 (stride 0x1B4, CWalkMesh* m_pWalkMesh at +0x34) and room count m_nNumRooms at +0x20C.
 * - vPos (Vector3 by value, stack +0x04..+0x0C): query world position.
 * - bCheckWalkable (stack +0x10) and bCheckCamera (stack +0x14): mode selectors controlling walkmesh face filtering and placeable filter mask.
 * - Local structs: 0x24-byte SWalkProbe (m_nFaceMask +0x00, m_nHitFace +0x10, m_fHitZ +0x1C) and 0x6C-byte SCollisionResult (six zero-initialized SInitVec3 fields with m_vHitPos at +0x08, m_fBestDist at +0x5C, m_nFilterMask at +0x60).
 * 
 * Algorithm and side effects:
 * Initializes fResult = -9.0f and SWalkProbe via InitA(-1, 1) and InitB(-1, 1), then scans m_pRooms via GetRoom(i) for the first room with a non-null walkmesh (returning -9.0f if none exists). Selects face mask via GetCameraMask (+0x4C) if bCheckCamera, GetWalkMask (+0x58) if bCheckWalkable, else 0, and calls FindWalkMeshAt(&vPos, &probe, 0). When a room is hit, validates the hit face via IsCameraFace (+0x68) or IsWalkableFace (+0x64) before accepting probe.m_fHitZ. Next performs a vertical placeable sweep from vPos.z + 1000.0f down to vPos.z - 1000.0f (radius 0.01f, filter mask 0 when bCheckWalkable else 3 if bCheckCamera else 5, ignoring g_InvalidObjectID) via TestPlaceables, updating fResult when a higher hit Z is found.
 * 
 * Codegen notes:
 * Expressing the room scan as pRoom = (GetRoom(i)->m_pWalkMesh != 0) ? GetRoom(i) : 0 assigns pRoom to EAX, i to ECX, and m_nNumRooms to ESI with exact add ecx, 1 / add edx, 0x1b4 strength reduction.
 */

#include "je_common.h"

struct CObjectID {
    uint32_t m_nID;

    CObjectID(const CObjectID& rhs) {
        if (this != &rhs) {
            m_nID = rhs.m_nID;
        }
    }
};

extern CObjectID g_InvalidObjectID;

struct SInitVec3 {
    float x, y, z;
    SInitVec3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct SCollisionResult {
    int m_nField00;      // +0x00
    int m_nField04;      // +0x04
    SInitVec3 m_vHitPos; // +0x08 (z at +0x10 -> esp+0x60)
    SInitVec3 m_v1;      // +0x14
    SInitVec3 m_v2;      // +0x20
    SInitVec3 m_v3;      // +0x2C
    SInitVec3 m_v4;      // +0x38
    SInitVec3 m_v5;      // +0x44
    int m_nField50;      // +0x50
    int m_nField54;      // +0x54
    int m_nField58;      // +0x58
    float m_fBestDist;   // +0x5C
    int m_nFilterMask;   // +0x60
    int m_nField64;      // +0x64
    int m_nField68;      // +0x68 (total = 0x6C)

    __forceinline SCollisionResult() {
        m_nField00 = 0;
        m_nField54 = 0;
        m_nField04 = -1;
        m_nField50 = -1;
        m_fBestDist = 3.402823466e+38f;
        m_nFilterMask = -1;
        m_nField64 = 0;
        m_nField68 = 0;
        m_nField58 = 0;
    }
};

struct SWalkProbe {
    uint32_t m_nFaceMask; // +0x00
    uint32_t m_pad04[3];  // +0x04..0x0C
    int m_nHitFace;       // +0x10
    uint32_t m_pad14[2];  // +0x14..0x18
    float m_fHitZ;        // +0x1C
    uint32_t m_pad20;     // +0x20 (total = 0x24)

    void InitA(int a, int b);
    void InitB(int a, int b);
};

struct CWalkMesh {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual uint32_t GetCameraMask() = 0;         // +0x4C
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual uint32_t GetWalkMask() = 0;           // +0x58
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual int IsWalkableFace(int nFace) = 0;    // +0x64
    virtual int IsCameraFace(int nFace) = 0;      // +0x68
};

struct SRoomTile {
    uint32_t m_pad00[0x0D]; // +0x00..0x30
    CWalkMesh* m_pWalkMesh; // +0x34
    uint32_t m_pad38[0x5F]; // +0x38..0x1B0 (total = 0x1B4)
};

struct CCollisionManager {
    uint8_t m_pad00[0x1C4];
    SRoomTile* m_pRooms; // +0x1C4
    uint8_t m_pad1C8[0x44];
    int m_nNumRooms;     // +0x20C

    SRoomTile* GetRoom(int nIndex) {
        if (nIndex >= 0 && nIndex < m_nNumRooms) {
            return &m_pRooms[nIndex];
        }
        return 0;
    }

    SRoomTile* FindWalkMeshAt(Vector3* pPos, SWalkProbe* pProbe, int nArg);
    int TestPlaceables(Vector3* pTop, Vector3* pBot, float fRadius, SCollisionResult* pResult, int nArg, CObjectID idIgnore);
    float GetGroundHeight(Vector3 vPos, int bCheckWalkable, int bCheckCamera);
};

float CCollisionManager::GetGroundHeight(Vector3 vPos, int bCheckWalkable, int bCheckCamera) {
    float fResult = -9.0f;
    SWalkProbe probe;
    probe.InitA(-1, 1);
    probe.InitB(-1, 1);

    SRoomTile* pRoom = 0;
    for (int i = 0; i < m_nNumRooms && pRoom == 0; i++) {
        pRoom = (GetRoom(i)->m_pWalkMesh != 0) ? GetRoom(i) : 0;
    }

    if (pRoom == 0) {
        return -9.0f;
    }

    if (bCheckCamera != 0) {
        probe.m_nFaceMask = pRoom->m_pWalkMesh->GetCameraMask();
    } else if (bCheckWalkable != 0) {
        probe.m_nFaceMask = pRoom->m_pWalkMesh->GetWalkMask();
    } else {
        probe.m_nFaceMask = 0;
    }

    SRoomTile* pHitRoom = FindWalkMeshAt(&vPos, &probe, 0);
    if (pHitRoom != 0) {
        if (bCheckCamera != 0) {
            if (pHitRoom->m_pWalkMesh->IsCameraFace(probe.m_nHitFace)) {
                fResult = probe.m_fHitZ;
            }
        } else if (bCheckWalkable != 0) {
            if (pHitRoom->m_pWalkMesh->IsWalkableFace(probe.m_nHitFace)) {
                fResult = probe.m_fHitZ;
            }
        } else {
            fResult = probe.m_fHitZ;
        }

        Vector3 vTop;
        vTop.x = vPos.x;
        vTop.y = vPos.y;
        vTop.z = vPos.z + 1000.0f;

        Vector3 vBot;
        vBot.x = vPos.x;
        vBot.y = vPos.y;
        vBot.z = vPos.z - 1000.0f;

        SCollisionResult result;
        if (bCheckWalkable != 0) {
            result.m_nFilterMask = 0;
        } else {
            result.m_nFilterMask = (bCheckCamera != 0) ? 3 : 5;
        }

        if (!TestPlaceables(&vTop, &vBot, 0.01f, &result, 0, g_InvalidObjectID)) {
            if (result.m_vHitPos.z > fResult) {
                fResult = result.m_vHitPos.z;
            }
        }
    }

    return fResult;
}
