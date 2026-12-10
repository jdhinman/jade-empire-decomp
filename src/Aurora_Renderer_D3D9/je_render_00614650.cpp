// Function: je_render_00614650
// Address:  0x00614650 (248 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:20:24.333Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00614650
/*
 * Notes:
 * Subsystem & Role:
 * `IntersectRoomGeometry` (0x00614650, 248 bytes) is a cdecl narrow-phase room raycast helper in `Aurora_Renderer_D3D9.cpp` (invoked by `CAreaGeometry::RaycastRooms` at 0x00615c30). It tests a 3D line segment against a room's primary walkmesh first and, unless walkmesh-only filtering is requested, tests each room mesh whose AABB intersects the segment.
 * 
 * Parameters & Key Struct Offsets:
 * - `pRoom` (`CRoom*`, `[esp+0x14]` -> `EDI`): Room container with `+0x30` `CRaycastSurface** m_ppMeshes`, `+0x34` `int32_t m_nNumMeshes`, and `+0x48` `CRaycastSurface* m_pWalkmesh`.
 * - `vStart` (`CVector3`, 12 bytes by value at `[esp+0x18..0x20]`): Ray start point.
 * - `vEnd` (`CVector3`, 12 bytes by value at `[esp+0x24..0x2c]`): Ray end point.
 * - `pOutHitPos` (`CVector3*`, `[esp+0x30]`): Output hit position pointer forwarded to virtual `Raycast`.
 * - `pHitInfo` (`CRayHitInfo*`, `[esp+0x34]` -> `EBP`): Raycast options/output struct with `+0xa1` `uint8_t m_bWalkmeshOnly`.
 * - `CRaycastSurface`: `+0x54` `CVector3 m_vBoundsMin`, `+0x60` `CVector3 m_vBoundsMax`, vtable `+0x20` (slot 8) `Raycast(CVector3, CVector3, CVector3*, CRayHitInfo*, float)`.
 * - `g_nLastRaycastState` (`int32_t`, 0x0079e878): Global raycast state cleared to `0` at function entry.
 * 
 * Algorithm & Side Effects:
 * 1. Clears `g_nLastRaycastState = 0`.
 * 2. If `pRoom->m_pWalkmesh != 0`, invokes `pRoom->m_pWalkmesh->Raycast(vStart, vEnd, pOutHitPos, pHitInfo, 1.0f)`; returns `1` immediately on hit.
 * 3. If `pHitInfo->m_bWalkmeshOnly != 0`, returns `0` without testing secondary meshes.
 * 4. Iterates `i = 0 .. pRoom->m_nNumMeshes - 1`: tests `IntersectSegmentAABB(&vStart, &vEnd, &pMesh->m_vBoundsMin, &pMesh->m_vBoundsMax)` (`0x005c2320`, cdecl) and, on AABB overlap, calls `pMesh->Raycast(vStart, vEnd, pOutHitPos, pHitInfo, 1.0f)`, returning `1` on first hit.
 * 5. Returns `0` if nothing is hit.
 * 
 * Edge Cases & Compiler Codegen Details:
 * - Rooms without a walkmesh (`m_pWalkmesh == 0`) or with zero meshes (`m_nNumMeshes <= 0`) are handled cleanly.
 * - Under MSVC 7.1 `/O2`, `ebx` is zeroed once (`xor ebx, ebx`) and reused as the zero constant for `g_nLastRaycastState`, the NULL/flag checks, and the loop index `i`, while each `Raycast` call copies `vEnd` and `vStart` by value via two `sub esp, 0xc` blocks (`93/93` instructions, `stack_delta = 0`).
 */

struct CVector3 {
    float x;
    float y;
    float z;
};

struct CRayHitInfo {
    uint8_t m_pad00[0xa1];
    uint8_t m_bWalkmeshOnly;
};

class CRaycastSurface {
public:
    uint8_t  m_pad04[0x50];
    CVector3 m_vBoundsMin;
    CVector3 m_vBoundsMax;

    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual int32_t Raycast(
        CVector3 vStart,
        CVector3 vEnd,
        CVector3* pOutHitPos,
        CRayHitInfo* pHitInfo,
        float fMaxDist
    );
};

class CRoom {
public:
    uint8_t           m_pad00[0x30];
    CRaycastSurface** m_ppMeshes;
    int32_t           m_nNumMeshes;
    uint8_t           m_pad38[0x10];
    CRaycastSurface*  m_pWalkmesh;
};

extern "C" int32_t IntersectSegmentAABB(
    const CVector3* pStart,
    const CVector3* pEnd,
    const CVector3* pMin,
    const CVector3* pMax
);

extern int32_t g_nLastRaycastState;

int32_t IntersectRoomGeometry(
    CRoom* pRoom,
    CVector3 vStart,
    CVector3 vEnd,
    CVector3* pOutHitPos,
    CRayHitInfo* pHitInfo
) {
    g_nLastRaycastState = 0;

    if (pRoom->m_pWalkmesh != 0) {
        if (pRoom->m_pWalkmesh->Raycast(vStart, vEnd, pOutHitPos, pHitInfo, 1.0f)) {
            return 1;
        }
    }

    if (pHitInfo->m_bWalkmeshOnly != 0) {
        return 0;
    }

    for (int32_t i = 0; i < pRoom->m_nNumMeshes; ++i) {
        CRaycastSurface* pMesh = pRoom->m_ppMeshes[i];
        if (IntersectSegmentAABB(&vStart, &vEnd, &pMesh->m_vBoundsMin, &pMesh->m_vBoundsMax)) {
            if (pMesh->Raycast(vStart, vEnd, pOutHitPos, pHitInfo, 1.0f)) {
                return 1;
            }
        }
    }

    return 0;
}
