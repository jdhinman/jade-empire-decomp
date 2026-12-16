// Function: je_crt_00469690
// Address:  0x00469690 (231 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:01:51.336Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00469690
/*
 * Notes:
 * Engine subsystem & purpose: CRoomSurfaceMesh::GetSurfaceMaterial (VA 0x00469690, 231 bytes, Engine_Runtime_CRT.cpp; Android unstripped symbol CRoomSurfaceMesh::GetSurfaceMaterial(Vector)) queries the walkmesh surface material ID directly below/above a world-space point by casting a vertical ray segment from z=+1000.0f to z=-1000.0f against the room surface mesh. Called by je_crt_004c6be0 (e.g., to test whether a non-player actor stands on surface material 0x16).
 * 
 * Calling convention & ABI: __thiscall with CRoomSurfaceMesh* this in ECX (saved to ESI), taking a 12-byte CVector3 vWorldPos by value on the stack (3 dwords, cleaned via ret 0xc). Local stack frame is 0x48 bytes holding vEnd ([esp+0x04..0x0c]), vStart ([esp+0x10..0x18]), vLocal ([esp+0x1c..0x24]), and CRoomSurfaceMeshHitInfo hit ([esp+0x28..0x48]). Returns the uint32_t surface material index in EAX (0 if no face was hit).
 * 
 * Struct layouts & callee/caller relationships: Calls virtual TransformWorldToLocal(const CVector3&) at vtable+0x78 (hidden sret pointer to vLocal at [esp+0x20] before push), then invokes CRoomSurfaceMesh::CheckAABBAll (je_game_00469400, __thiscall, ret 0x1c) passing vStart and vEnd by value along with &hit. CRoomSurfaceMeshHitInfo (0x24 bytes, confirmed against matched callee je_game_00469400) contains: uint32_t m_nRequirements (+0x00, set to 0xf), int32_t m_eCombinationType (+0x04, set to 1), int32_t m_nReserved08 (+0x08, 0), int32_t m_bHit (+0x0c, 0), int32_t m_nFaceId (+0x10, initialized to -1), CVector3 m_vHitPos (+0x14..+0x1c, zeroed), and uint32_t m_nMaterialId (+0x20, 0). If hit.m_nFaceId != -1, calls virtual GetFaceSurfaceFlags(int32_t) at vtable+0x60 and right-shifts the flags by 4 bits (>> 4) to extract the material index.
 * 
 * Edge cases & invariants: If the vertical ray misses all geometry (hit.m_nFaceId == -1), returns 0 immediately without calling GetFaceSurfaceFlags. The vertical ray bounds are hardcoded to +1000.0f (0x447a0000) and -1000.0f (0xc47a0000) in local room coordinates.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen rationale: Placing m_vHitPos at its true offset +0x14 and m_nMaterialId at +0x20 (initializing m_nMaterialId = 0 before m_vHitPos = CVector3() in the constructor) causes MSVC to zero the temporary CVector3 at [esp+0x04..0x0c] using EAX=0 and copy its three components into [esp+0x3c]=EAX, [esp+0x40]=ECX, [esp+0x44]=EDX while storing m_nMaterialId at [esp+0x48]=EAX, reproducing all 70/70 instructions identically.
 */

#include "je_common.h"

struct CVector3 {
    float x, y, z;

    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CRoomSurfaceMeshHitInfo {
    uint32_t m_nRequirements;
    int32_t m_eCombinationType;
    int32_t m_nReserved08;
    int32_t m_bHit;
    int32_t m_nFaceId;
    CVector3 m_vHitPos;
    uint32_t m_nMaterialId;

    CRoomSurfaceMeshHitInfo()
    {
        m_nReserved08 = 0;
        m_bHit = 0;
        m_nFaceId = -1;
        m_nMaterialId = 0;
        m_vHitPos = CVector3();
    }
};

class CRoomSurfaceMesh {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4C();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5C();
    virtual uint32_t GetFaceSurfaceFlags(int32_t nFaceId);
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6C();
    virtual void Slot70();
    virtual void Slot74();
    virtual CVector3 TransformWorldToLocal(const CVector3& vWorld);

    int32_t CheckAABBAll(CVector3 vStart, CVector3 vEnd, CRoomSurfaceMeshHitInfo* pHit);
    uint32_t GetSurfaceMaterial(CVector3 vWorldPos);
};

uint32_t CRoomSurfaceMesh::GetSurfaceMaterial(CVector3 vWorldPos)
{
    CVector3 vLocal = TransformWorldToLocal(vWorldPos);
    CRoomSurfaceMeshHitInfo hit;
    CVector3 vStart(vLocal.x, vLocal.y, 1000.0f);
    CVector3 vEnd(vLocal.x, vLocal.y, -1000.0f);
    hit.m_nRequirements = 0xf;
    hit.m_eCombinationType = 1;
    CheckAABBAll(vStart, vEnd, &hit);
    if (hit.m_nFaceId == -1) {
        return 0;
    }
    return GetFaceSurfaceFlags(hit.m_nFaceId) >> 4;
}
