// Function: je_game_00682180
// Address:  0x00682180 (283 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:26:31.603Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00682180
/*
 * Notes:
 * `CWalkmeshArea::GetGroundHeight` (at `0x00682180`, 283 bytes) queries the walkmesh ground elevation at a 3D world position `(x, y, z)` by casting a vertical ray (`z + 1000.0f` to `z - 1000.0f`) against the area's array of walkmesh tiles and returning the intersected tile's exact height.
 * 
 * ### Parameters & Key Fields
 * - `this` (`CWalkmeshArea*`):
 *   - `+0x32c`: `CWalkmeshTile* m_pTiles` — contiguous array of `0x1b4`-byte walkmesh tile objects.
 *   - `+0x330`: `int32_t m_nTileCount` — number of active tiles in the area.
 * - `vPos` (`CFloatVec3`, passed by value): Query world position `(x, y, z)`.
 * - `bFlag` (`uint8_t`): Walkability/surface filter flag zero-extended and forwarded to `CWalkmeshTile::GetHeightAt` (`0x00467f20`).
 * 
 * ### Algorithm & Side Effects
 * 1. Constructs a 36-byte (`0x24`) `CWalkmeshQuery` scratch context via `CWalkmeshQuery(-1, 1)` (`0x004693b0`).
 * 2. Builds two vertical ray endpoints `vTop = (vPos.x, vPos.y, vPos.z + 1000.0f)` and `vBottom = (vPos.x, vPos.y, vPos.z - 1000.0f)` (`0x006e2f30` = `1000.0f`).
 * 3. Iterates `i = 0 .. m_nTileCount - 1`, calling `m_pTiles[i].LineIntersects(vTop, vBottom, &query, 1, 1)` (`0x00467d50`) until a tile intersects, recording `pFoundTile = &m_pTiles[i]` and breaking out of the loop.
 * 4. If a tile was hit, returns `pFoundTile->GetHeightAt(vPos, bFlag, 0)` (`0x00467f20`); otherwise returns `0.0f` (`0x006e1848`).
 * 
 * ### Compiler Codegen Notes
 * Using scalar `uint32_t` fields inside `CWalkmeshQuery` avoids triggering MSVC 7.1's `/GS` stack cookie (exact `sub esp, 0x3c` frame). MSVC strength-reduces the tile scan with a `+0x1b4` byte offset `ebx`, then recomputes `i * 0x1b4` after the break via shift/subtract instructions (`(((i * 7) * 8 - i) * 2 - i) * 4`).
 */

#include "je_common.h"

struct CFloatVec3 {
    float x;
    float y;
    float z;

    CFloatVec3() {}
    CFloatVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

class CWalkmeshQuery {
public:
    uint32_t m_nF00, m_nF04, m_nF08, m_nF0C;
    uint32_t m_nF10, m_nF14, m_nF18, m_nF1C;
    uint32_t m_nF20;
    CWalkmeshQuery(int32_t nParam1, int32_t nParam2);
};

class CWalkmeshTile {
public:
    uint8_t m_pad00[0x1B4];

    int32_t LineIntersects(CFloatVec3 vStart, CFloatVec3 vEnd, CWalkmeshQuery* pQuery, int32_t bFlag1, int32_t bFlag2);
    float GetHeightAt(CFloatVec3 vPos, int32_t nFlag1, int32_t nFlag2);
};

class CWalkmeshArea {
public:
    uint8_t m_pad00[0x32C];
    CWalkmeshTile* m_pTiles;
    int32_t m_nTileCount;

    float GetGroundHeight(CFloatVec3 vPos, uint8_t bFlag);
};

float CWalkmeshArea::GetGroundHeight(CFloatVec3 vPos, uint8_t bFlag) {
    CWalkmeshQuery query(-1, 1);
    CFloatVec3 vBottom;
    CFloatVec3 vTop;
    vTop = CFloatVec3(vPos.x, vPos.y, vPos.z + 1000.0f);
    vBottom = CFloatVec3(vPos.x, vPos.y, vPos.z - 1000.0f);

    CWalkmeshTile* pFoundTile = 0;
    for (int32_t i = 0; i < m_nTileCount; ++i) {
        if (m_pTiles[i].LineIntersects(vTop, vBottom, &query, 1, 1)) {
            pFoundTile = &m_pTiles[i];
            break;
        }
    }

    if (pFoundTile) {
        return pFoundTile->GetHeightAt(vPos, bFlag, 0);
    }
    return 0.0f;
}
