// Function: je_ai_00475f80
// Address:  0x00475f80 (185 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:29:59.348Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00475f80
/*
 * Notes:
 * Role & Subsystem:
 * Hexagonal walkmesh / spatial grid coordinate helper (`CHexWalkMeshGrid::GetHexCenter`) in the Jade Empire: Special Edition AI pathing subsystem (`AI_Pathing_WalkMesh.cpp`, VA 0x00475f80, 185 bytes). Converts a linear zero-based hexagonal cell index into its 2D world-space center coordinates (`z = 0.0f`) on a pointy-top offset hex grid.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CHexWalkMeshGrid` instance with fields:
 *   - `+0x0c`: `int m_nGridWidth` — signed column count per row.
 *   - `+0x1c`: `float m_fHexRadius` — outer circumradius of each hexagon (vertical row step is `1.5f * m_fHexRadius`).
 *   - `+0x24`: `float m_fHexApothem` — inner radius (`sqrt(3)/2 * radius`, half the horizontal distance between adjacent hex centers).
 *   - `+0x28`: `float m_fOriginX` — world-space X origin of cell 0.
 *   - `+0x2c`: `float m_fOriginY` — world-space Y origin of cell 0.
 * - `outPos` (`Vector3&`, `[esp+0x4]`): output world position receiving `(x, y, 0.0f)`.
 * - `nHexIndex` (`uint32_t`, `[esp+0x8]`): unsigned linear cell index.
 * 
 * Algorithm & Side Effects:
 * 1. Computes column `nCol = nHexIndex % m_nGridWidth` (unsigned remainder via `div`) and row `nRow = (int)((float)nHexIndex / m_nGridWidth)` (float division by signed `m_nGridWidth` truncated to `int` and stored in `uint32_t`).
 * 2. For even rows (`(nRow & 1) == 0`), computes `fX = ((float)nCol * m_fHexApothem) * 2.0f + m_fOriginX`.
 * 3. For odd rows (`(nRow & 1) != 0`), offsets horizontally by one apothem: `fX = ((float)nCol * 2.0f + 1.0f) * m_fHexApothem + m_fOriginX`.
 * 4. Computes `fY = (float)nRow * m_fHexRadius * 1.5f + m_fOriginY` and writes `outPos.z = 0.0f`, `outPos.x = fX`, `outPos.y = fY`.
 * 
 * Compiler Codegen Details:
 * Using `float` literals (`2.0f`, `1.0f`, `1.5f`), unsigned `uint32_t` for `nHexIndex`/`nCol`/`nRow`, and signed `int` for `m_nGridWidth` reproduces the exact 4-byte stack frame (`push ecx`), `DWORD PTR` `2^32` float bias (`0x4f800000`), `fidiv` by signed `m_nGridWidth`, `/G7` inline `fnstcw`/`or ah,0xc`/`fldcw`/`fistp` truncation, and `fxch st(1)` + `fstp` output store sequence.
 */

#include "je_common.h"

class CHexWalkMeshGrid {
public:
    unsigned char m_pad00[0x0c];
    int m_nGridWidth;
    unsigned char m_pad10[0x0c];
    float m_fHexRadius;
    unsigned char m_pad20[0x04];
    float m_fHexApothem;
    float m_fOriginX;
    float m_fOriginY;

    void GetHexCenter(Vector3& outPos, uint32_t nHexIndex);
};

void CHexWalkMeshGrid::GetHexCenter(Vector3& outPos, uint32_t nHexIndex) {
    uint32_t nCol = nHexIndex % m_nGridWidth;
    uint32_t nRow = (int)((float)nHexIndex / m_nGridWidth);

    float fX;
    if ((nRow & 1) == 0) {
        fX = ((float)nCol * m_fHexApothem) * 2.0f;
    } else {
        fX = ((float)nCol * 2.0f + 1.0f) * m_fHexApothem;
    }
    fX += m_fOriginX;
    float fY = (float)nRow * m_fHexRadius * 1.5f + m_fOriginY;

    outPos.z = 0.0f;
    outPos.x = fX;
    outPos.y = fY;
}
