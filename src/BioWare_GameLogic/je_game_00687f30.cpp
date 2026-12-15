// Function: je_game_00687f30
// Address:  0x00687f30 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:57:44.681Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00687f30
/*
 * Notes:
 * Subsystem & Role:
 * `CWalkMeshGeometry::GetFaceVertexIndex` is an indexed triangle/walkmesh face accessor in `BioWare_GameLogic.cpp` (called by pathfinding/collision routines at `0x6825c0`, `0x6936b0`, `0x693950`, and `0x693d30`). Given a face index and corner index (0, 1, or 2), it returns the corresponding vertex index from the face array or `-1` on out-of-range inputs.
 * 
 * Parameters & Key Offsets:
 * - `__thiscall` method taking `(int nFaceIndex, int nCornerIndex)` (callee cleans 8 bytes via `ret 0x8`) and returning `int` in `eax`.
 * - `CWalkMeshGeometry` layout:
 *   - `+0x10`: `CWalkMeshFace* m_pFaces` (contiguous array of 12-byte triangle face structs, each containing three 32-bit vertex indices: `m_nVertex0` at `+0x0`, `m_nVertex1` at `+0x4`, `m_nVertex2` at `+0x8`)
 *   - `+0x14`: `int m_nFaceCount` (number of valid faces in `m_pFaces`)
 * 
 * Algorithm, Edge Cases & Codegen:
 * - Validates `nFaceIndex >= 0 && nFaceIndex < m_nFaceCount`; out-of-bounds face indices return `-1` (`or eax, 0xffffffff`).
 * - Switches on `nCornerIndex` across cases `0`, `1`, and `2`, indexing `m_pFaces[nFaceIndex]` with stride 12 (`lea reg, [eax + eax*2]; mov eax, [base + reg*4 + offset]`) and returning the selected corner vertex index; any other corner index falls through to `-1`.
 * - MSVC 7.1 `/O2 /G7` lowers the 3-case switch to a cascaded subtraction chain (`sub edx, 0; je; sub edx, 1; je; sub edx, 1; jne`) with inlined `ret 0x8` epilogues per case.
 */

#include "je_common.h"

struct CWalkMeshFace {
    int m_nVertex0;
    int m_nVertex1;
    int m_nVertex2;
};

class CWalkMeshGeometry {
public:
    unsigned char m_pad00[0x10];
    CWalkMeshFace* m_pFaces;
    int m_nFaceCount;

    int GetFaceVertexIndex(int nFaceIndex, int nCornerIndex);
};

int CWalkMeshGeometry::GetFaceVertexIndex(int nFaceIndex, int nCornerIndex) {
    if (nFaceIndex < 0 || nFaceIndex >= m_nFaceCount) {
        return -1;
    }

    switch (nCornerIndex) {
    case 0:
        return m_pFaces[nFaceIndex].m_nVertex0;
    case 1:
        return m_pFaces[nFaceIndex].m_nVertex1;
    case 2:
        return m_pFaces[nFaceIndex].m_nVertex2;
    default:
        return -1;
    }
}
