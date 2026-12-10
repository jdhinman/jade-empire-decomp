// Function: je_game_004ad500
// Address:  0x004ad500 (280 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:39:58.013Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ad500
/*
 * Notes:
 * `CNWSArea::TestLineOfSight` (at `0x004ad500`, 280 bytes) tests line-of-sight between two 3D world positions across all walkmesh tiles in an area, recording the closest obstruction hit point into `*pOutHit` and returning `1` if clear or `0` if blocked.
 * 
 * ### Parameters & Key Fields
 * - `this` (`CNWSArea*`):
 *   - `+0x1c4`: `CWalkmeshTile* m_pTiles` — contiguous array of `0x1b4`-byte walkmesh tiles, each queried via `CWalkmeshTile::LineOfSight(CFloatVec3, CFloatVec3, CFloatVec3*)` (`0x00467e60`).
 *   - `+0x20c`: `int32_t m_nTileCount` — number of walkmesh tiles in the area.
 * - `pStart` (`const CFloatVec3*`): Ray origin in world coordinates.
 * - `pEnd` (`const CFloatVec3*`): Ray target endpoint in world coordinates.
 * - `pOutHit` (`CFloatVec3*`): Output buffer receiving the closest blocking intersection point; if null, the function immediately returns `1` without scanning tiles.
 * 
 * ### Algorithm & Side Effects
 * 1. Initializes local `vHit(0, 0, 0)`, `fMinDistSq = 10000000.0f` (`0x4b189680`), and `bClear = 1`.
 * 2. Returns `1` immediately if `pOutHit == NULL`.
 * 3. Iterates `i = 0 .. m_nTileCount - 1`, invoking `m_pTiles[i].LineOfSight(*pStart, *pEnd, &vHit)`:
 *    - Whenever a tile reports obstruction (`== 0`), computes squared Euclidean distance `fDistSq = dz^2 + dy^2 + dx^2` from `*pStart` to `vHit`.
 *    - If `fDistSq < fMinDistSq`, updates `fMinDistSq = fDistSq`, copies `*pOutHit = vHit`, and sets `bClear = 0`.
 * 4. Returns `bClear`.
 * 
 * ### Compiler Codegen Notes
 * MSVC 7.1 `/O2` allocates a 20-byte (`sub esp, 0x14`) stack frame holding `fMinDistSq`, `bClear`, and `vHit`, strength-reduces tile indexing using a `+0x1b4` byte offset register `edi`, computes `fDz*fDz + fDy*fDy + fDx*fDx` purely on the x87 stack, and compiles `fDistSq < fMinDistSq` into `fcom [esp+0x10]; fnstsw ax; test ah, 0x5; jp` with a branch-taken `fstp st(0)` cleanup path.
 */

#include "je_common.h"

struct CFloatVec3 {
    float x;
    float y;
    float z;

    CFloatVec3() {}
    CFloatVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

class CWalkmeshTile {
public:
    uint8_t m_pad00[0x1B4];
    int32_t LineOfSight(CFloatVec3 vStart, CFloatVec3 vEnd, CFloatVec3* pOutHit);
};

class CNWSArea {
public:
    uint8_t m_pad00[0x1C4];
    CWalkmeshTile* m_pTiles;
    uint8_t m_pad1C8[0x44];
    int32_t m_nTileCount;

    int32_t TestLineOfSight(const CFloatVec3* pStart, const CFloatVec3* pEnd, CFloatVec3* pOutHit);
};

int32_t CNWSArea::TestLineOfSight(const CFloatVec3* pStart, const CFloatVec3* pEnd, CFloatVec3* pOutHit) {
    CFloatVec3 vHit(0.0f, 0.0f, 0.0f);
    float fMinDistSq = 10000000.0f;
    int32_t bClear = 1;

    if (!pOutHit) {
        return 1;
    }

    for (int32_t i = 0; i < m_nTileCount; ++i) {
        if (!m_pTiles[i].LineOfSight(*pStart, *pEnd, &vHit)) {
            float fDx = vHit.x - pStart->x;
            float fDy = vHit.y - pStart->y;
            float fDz = vHit.z - pStart->z;
            float fDistSq = fDz * fDz + fDy * fDy + fDx * fDx;
            if (fDistSq < fMinDistSq) {
                fMinDistSq = fDistSq;
                *pOutHit = vHit;
                bClear = 0;
            }
        }
    }

    return bClear;
}
