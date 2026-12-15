// Function: je_game_00467f20
// Address:  0x00467f20 (58 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:08:24.622Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00467f20
/*
 * Notes:
 * CSWArea::ComputeHeight(Vector3 vPosition, int nFaceHint, int bIgnoreObjects) queries the vertical terrain/floor elevation at a world-space position within an active game area (BioWare_GameLogic.cpp). It is a thin null-guarded wrapper around the area's walkmesh height solver, called by movement, pathfinding, UI placement, and object spawning routines across the game engine.
 * 
 * Parameters and object layout:
 * - `this` (ECX): pointer to the CSWArea instance. Offset 0x34 holds `CAurWalkmesh* m_pWalkmesh`, the area's walkmesh/collision height-query object.
 * - `vPosition` (`[esp+0x4..0xC]`): 12-byte Vector3 passed by value representing the query point (x, y, z).
 * - `nFaceHint` (`[esp+0x10]`): 32-bit integer hint/filter argument forwarded directly to the walkmesh query.
 * - `bIgnoreObjects` (`[esp+0x14]`): 32-bit integer flag forwarded directly to the walkmesh query.
 * 
 * Algorithm and side effects:
 * Initializes the return value `fHeight` to the BioWare Aurora invalid-height sentinel `-9.0f`. If `m_pWalkmesh` is non-null, forwards all arguments (copying `vPosition` by value onto the outgoing stack frame) to `CAurWalkmesh::ComputeHeight` and returns its x87 ST(0) floating-point result. If `m_pWalkmesh` is null, returns `-9.0f` directly without side effects.
 * 
 * Compiler codegen notes:
 * Under MSVC .NET 2003 (/O2 /Oy), initializing `float fHeight = -9.0f` before the null check causes the compiler to eagerly load `-9.0f` into x87 `ST(0)` (`fld`) prior to `test ecx, ecx; je`, then discard it with `fstp st(0)` on the non-null path before pushing `bIgnoreObjects`, `nFaceHint`, and copying the 12-byte `Vector3` via `sub esp, 0xc` and three DWORD moves. Cleans 0x14 bytes of stack arguments (`ret 0x14`).
 */

#include "je_common.h"

class CAurWalkmesh {
public:
    float ComputeHeight(Vector3 vPosition, int nFaceHint, int bIgnoreObjects);
};

class CSWArea {
public:
    uint8_t m_pad00[0x34];
    CAurWalkmesh* m_pWalkmesh;

    float ComputeHeight(Vector3 vPosition, int nFaceHint, int bIgnoreObjects);
};

float CSWArea::ComputeHeight(Vector3 vPosition, int nFaceHint, int bIgnoreObjects) {
    float fHeight = -9.0f;
    if (m_pWalkmesh != 0) {
        fHeight = m_pWalkmesh->ComputeHeight(vPosition, nFaceHint, bIgnoreObjects);
    }
    return fHeight;
}
