// Function: je_game_004ae4c0
// Address:  0x004ae4c0 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:14:37.561Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ae4c0
/*
 * Notes:
 * Role & Subsystem:
 * CArea::StartTileAnimations (VA 0x004ae4c0, 51 bytes, __thiscall) is an area initialization/activation routine in BioWare_GameLogic.cpp (invoked by 0x004f2f70) that iterates over every tile in the area's tile array and triggers each tile's looping ambient animations (such as `animloop1` in callee 0x00467c30).
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX -> ESI): CArea pointer.
 *   - +0x1C4 (CAreaTile* m_pTiles): contiguous array of area tile structures.
 *   - +0x20C (int32_t m_nTileCount): signed count of tiles in m_pTiles.
 * - CAreaTile: 0x1B4 (436) bytes per entry.
 *   - Callee CAreaTile::StartLoopAnimations (VA 0x00467c30, __thiscall): starts looping model animations (`animloop1`, etc.) when the tile's model object at `+0x30` is present and active (`[model+0xf0] == 1`).
 * 
 * Algorithm & Edge Cases:
 * 1. Initializes loop index `i = 0` in EDI and tests `m_nTileCount <= 0`; if there are no tiles, exits immediately without touching EBX or dereferencing `m_pTiles`.
 * 2. Otherwise iterates `i` from `0` to `m_nTileCount - 1`, maintaining a byte offset in EBX advancing by `0x1B4` per iteration, recomputing `&m_pTiles[i]` (`[esi+0x1c4] + ebx`) on each pass, and invoking `StartLoopAnimations()`.
 * 3. Reloading `m_pTiles` and `m_nTileCount` from `[esi+0x1c4]` / `[esi+0x20c]` each iteration safely handles any aliasing across the external call.
 * 
 * Compiler Codegen Notes:
 * Compiled with MSVC .NET 2003 + `/G7` (Pentium 4 tuning: `add edi, 1` instead of `inc edi`). MSVC shrink-wraps `push ebx`/`pop ebx` inside the `m_nTileCount > 0` guard and strength-reduces the struct array stride into `add ebx, 0x1b4`, yielding an exact 19/19 instruction match.
 */

#include "je_common.h"

class CAreaTile {
public:
    unsigned char m_pad00[0x1B4];

    void StartLoopAnimations();
};

class CArea {
public:
    unsigned char m_pad00[0x1C4];
    CAreaTile* m_pTiles;
    unsigned char m_pad1C8[0x44];
    int32_t m_nTileCount;

    void StartTileAnimations();
};

void CArea::StartTileAnimations() {
    for (int32_t i = 0; i < m_nTileCount; ++i) {
        m_pTiles[i].StartLoopAnimations();
    }
}
