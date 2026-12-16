// Function: je_crt_00469d00
// Address:  0x00469d00 (319 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:03:31.262Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00469d00
/*
 * Notes:
 * Subsystem & Role: Walkmesh / Room Surface Collision (`CRoomSurfaceMesh::ComputeHeight(Vector, int, int)`, VA 0x00469d00, 319 bytes, called from `CWalkmeshTile::GetHeightAt` at 0x00467f20). Resolves the walkmesh floor elevation at a 3D query point `vPos` filtered by `nFlags` and `nMaterialMask`, returning `-9.0f` when no walkable/matching triangle covers the query coordinates.
 * 
 * ABI & Register Mapping: `__thiscall` (`this` = `CRoomSurfaceMesh*` in `ecx`, preserved in `ebx`; 20 bytes of stack arguments: 12-byte `Vector vPos` by value plus two 32-bit integer filter masks `nFlags` and `nMaterialMask`; callee-cleaned `ret 0x14`; returns `float` on x87 `ST(0)`; 0x2c-byte local stack frame). `edi` caches the returned triangle index (`nTriangle`), and `esi` caches the resolved `CCollisionMesh*` sub-mesh pointer.
 * 
 * Class Hierarchy, Vtable Offsets & Callees: `CRoomSurfaceMesh` derives from `CCollisionMesh` and invokes sibling same-TU method `CRoomSurfaceMesh::FindTriangle` (0x004697c0) with query vector `&vPos`, filter args, direction `Vector(1.0f, 1.0f, 0.0f)`, out-pointer `&pSubMesh`, and combination type `0`. Virtual calls on `CCollisionMesh`: `+0x20` `GetTriangleVertices(int, int*, int*, int*)`, `+0x24` `GetVertex(int, Vector*)`, `+0x6c` `GetTrianglePlaneD(int)`, `+0x74` `GetTriangleNormal(int)`, and `+0x84` `TransformToWorld(const Vector&)`. External `__cdecl` math helpers: `PlaneHeightAtPoint(const Vector&, const Vector&, const Vector&)` (0x005c4730) and `PlaneHeightAtPoint(const Vector&, float, const Vector&)` (0x005c0e10).
 * 
 * Behavior & Edge Cases: If `FindTriangle` returns `-1` (`0xffffffff`), immediately returns sentinel `-9.0f` (`0xc1100000`). If a sub-mesh `pSubMesh` was hit, transforms its triangle normal into world space, retrieves vertex index `nVert0` and its world position `vPlanePoint`, and evaluates `PlaneHeightAtPoint(vWorldNormal, vPlanePoint, vPos)`. Otherwise evaluates the room mesh's own plane equation via `GetTrianglePlaneD` and `GetTriangleNormal` at `(vPos.x, vPos.y, -9.0f)`.
 * 
 * MSVC .NET 2003 Codegen Rationale: Because `FindTriangle` (0x004697c0) and `ComputeHeight` (0x00469d00) reside in the same translation unit (`RoomSurfaceMesh.cpp`), MSVC 7.1's intra-TU alias analysis knows `&pSubMesh` does not escape to an unknown external function, allowing `pSubMesh` to load directly into `esi` (`mov esi, [esp+0xc]; test esi, esi`) instead of pre-coalescing into `ecx` with a redundant copy. Declaring `int32_t nVert0, nVert1, nVert2;` alongside `pSubMesh` at function scope lets `nVert0` and `nVert2` reuse dead stack argument slots `[esp+0x4c]`/`[esp+0x48]` while preventing `nVert1` (`[esp+0x10]`) from coalescing with `pSubMesh` (`[esp+0x0c]`), yielding the exact `sub esp, 0x2c` frame and 100% instruction match.
 */

struct Vector {
    float x;
    float y;
    float z;

    Vector() {}
    Vector(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};

class CCollisionMesh {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void GetTriangleVertices(int32_t nTriangle, int32_t* pV0, int32_t* pV1, int32_t* pV2);
    virtual void GetVertex(int32_t nVertIdx, Vector* pOutPos);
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
    virtual float GetTrianglePlaneD(int32_t nTriangle);
    virtual void VFunc70();
    virtual Vector GetTriangleNormal(int32_t nTriangle);
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual Vector TransformToWorld(const Vector& vNormal);
};

class CRoomSurfaceMesh : public CCollisionMesh {
public:
    int32_t FindTriangle(const Vector* pPos, int32_t nFlags, int32_t nMaterialMask, Vector vDir, CCollisionMesh** ppHitMesh, int32_t nCombType);
    float ComputeHeight(Vector vPos, int32_t nFlags, int32_t nMaterialMask);
};

float __cdecl PlaneHeightAtPoint(const Vector& vNormal, const Vector& vPlanePoint, const Vector& vQuery);
float __cdecl PlaneHeightAtPoint(const Vector& vNormal, float fPlaneD, const Vector& vQuery);

__declspec(noinline) int32_t CRoomSurfaceMesh::FindTriangle(const Vector* pPos, int32_t nFlags, int32_t nMaterialMask, Vector vDir, CCollisionMesh** ppHitMesh, int32_t nCombType) {
    VFunc00();
    *ppHitMesh = this;
    return nFlags;
}

float CRoomSurfaceMesh::ComputeHeight(Vector vPos, int32_t nFlags, int32_t nMaterialMask) {
    CCollisionMesh* pSubMesh = 0;
    int32_t nVert0, nVert1, nVert2;
    int32_t nTriangle = FindTriangle(&vPos, nFlags, nMaterialMask, Vector(1.0f, 1.0f, 0.0f), &pSubMesh, 0);
    if (nTriangle == -1) {
        return -9.0f;
    }

    Vector vPlanePoint(0.0f, 0.0f, 0.0f);
    if (pSubMesh) {
        Vector vWorldNormal = pSubMesh->TransformToWorld(pSubMesh->GetTriangleNormal(nTriangle));
        pSubMesh->GetTriangleVertices(nTriangle, &nVert0, &nVert1, &nVert2);
        pSubMesh->GetVertex(nVert0, &vPlanePoint);
        return PlaneHeightAtPoint(vWorldNormal, vPlanePoint, vPos);
    } else {
        return PlaneHeightAtPoint(GetTriangleNormal(nTriangle), GetTrianglePlaneD(nTriangle), Vector(vPos.x, vPos.y, -9.0f));
    }
}
