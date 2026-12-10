// Function: je_render_00615c30
// Address:  0x00615c30 (247 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:10:38.395Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00615c30
/*
 * Notes:
 * Subsystem & Role:
 * `CAreaGeometry::RaycastRooms` (0x00615c30, 247 bytes) is a `__thiscall` spatial ray/segment intersection query in `Aurora_Renderer_D3D9.cpp`. It iterates over all rooms in the area's room array, performs a broad-phase segment-vs-AABB rejection test per room, delegates to narrow-phase room geometry intersection (`0x00614650`), and reports the first hit room and contact position.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ECX`, spilled to `[esp+0x10]`): `CAreaGeometry*` (`+0x0c` `CRoomArray* m_pRooms`, where `CRoomArray` holds `+0x00` `CRoom** m_pElements` and `+0x04` `int32_t m_nCount`).
 * - `pStart` (`const CVector3*`, `[esp+0x24]` -> `EBP`): Segment start point.
 * - `pEnd` (`const CVector3*`, `[esp+0x28]` -> `EBX`): Segment end point.
 * - `ppOutRoom` (`CRoom**`, `[esp+0x2c]`): Output pointer receiving the intersected `CRoom*` on hit.
 * - `pOutHitPos` (`CVector3*`, `[esp+0x30]`): Optional (nullable) output pointer receiving the hit coordinates.
 * - `pHitInfo` (`CRayHitInfo*`, `[esp+0x34]`): Hit record updated on collision (`+0x5c` `m_bHit = 1`, `+0x60` `CVector3 m_vHitPos`).
 * - `CRoom`: `+0x4c` `CVector3 m_vBoundsMin`, `+0x58` `CVector3 m_vBoundsMax`.
 * 
 * Algorithm & Side Effects:
 * 1. Default-initializes local `CVector3 vHitPos` to `(0.0f, 0.0f, 0.0f)`.
 * 2. Iterates `i` from `0` to `m_pRooms->m_nCount - 1`:
 *    - Fetches `pRoom = m_pRooms->m_pElements[i]`.
 *    - Calls `IntersectSegmentAABB(pStart, pEnd, &pRoom->m_vBoundsMin, &pRoom->m_vBoundsMax)` (`0x005c2320`, cdecl).
 *    - If the AABB intersects, calls `IntersectRoomGeometry(pRoom, *pStart, *pEnd, &vHitPos, pHitInfo)` (`0x00614650`, cdecl, passing both `CVector3` endpoints by value = 36 bytes total).
 *    - On first hit, sets `pHitInfo->m_bHit = 1`, `pHitInfo->m_vHitPos = vHitPos`, copies `vHitPos` into `*pOutHitPos` if non-NULL, stores `*ppOutRoom = pRoom`, and returns `1`.
 * 3. Returns `0` if no room is intersected.
 * 
 * Edge Cases & Compiler Codegen Details:
 * - `pOutHitPos` is explicitly NULL-checked; `ppOutRoom` and `pHitInfo` are assumed non-NULL on hit.
 * - Under MSVC 7.1 `/O2 /G7`, passing `*pStart` and `*pEnd` by value emits two 12-byte `sub esp, 0xc` stack copies before `call 0x614650; add esp, 0x24`, while the hit path caches `vHitPos` in `(ecx, edx, edi)` to write both `pHitInfo->m_vHitPos` and `*pOutHitPos` (`90/90` instructions, `stack_delta = 0`).
 */

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

class CRoom {
public:
    uint8_t  m_pad00[0x4c];
    CVector3 m_vBoundsMin;
    CVector3 m_vBoundsMax;
};

struct CRoomArray {
    CRoom** m_pElements;
    int32_t m_nCount;
};

struct CRayHitInfo {
    uint8_t  m_pad00[0x5c];
    int32_t  m_bHit;
    CVector3 m_vHitPos;
};

extern "C" int32_t IntersectSegmentAABB(
    const CVector3* pStart,
    const CVector3* pEnd,
    const CVector3* pMin,
    const CVector3* pMax
);

extern "C" int32_t IntersectRoomGeometry(
    CRoom* pRoom,
    CVector3 vStart,
    CVector3 vEnd,
    CVector3* pOutHitPos,
    CRayHitInfo* pHitInfo
);

class CAreaGeometry {
public:
    uint8_t     m_pad00[0xc];
    CRoomArray* m_pRooms;

    int32_t RaycastRooms(
        const CVector3* pStart,
        const CVector3* pEnd,
        CRoom** ppOutRoom,
        CVector3* pOutHitPos,
        CRayHitInfo* pHitInfo
    );
};

int32_t CAreaGeometry::RaycastRooms(
    const CVector3* pStart,
    const CVector3* pEnd,
    CRoom** ppOutRoom,
    CVector3* pOutHitPos,
    CRayHitInfo* pHitInfo
) {
    CVector3 vHitPos;
    for (int32_t i = 0; i < m_pRooms->m_nCount; ++i) {
        CRoom* pRoom = m_pRooms->m_pElements[i];
        if (IntersectSegmentAABB(pStart, pEnd, &pRoom->m_vBoundsMin, &pRoom->m_vBoundsMax)) {
            if (IntersectRoomGeometry(pRoom, *pStart, *pEnd, &vHitPos, pHitInfo)) {
                pHitInfo->m_bHit = 1;
                pHitInfo->m_vHitPos = vHitPos;
                if (pOutHitPos != 0) {
                    *pOutHitPos = vHitPos;
                }
                *ppOutRoom = pRoom;
                return 1;
            }
        }
    }
    return 0;
}
