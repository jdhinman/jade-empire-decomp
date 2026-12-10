// Function: je_res_0064e8d0
// Address:  0x0064e8d0 (273 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:26:04.643Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064e8d0
/*
 * Notes:
 * CMeshAdjacencyBuilder::FindSharedEdge (VA 0x0064e8d0, 273 bytes) searches subsequent faces of a triangle mesh (__thiscall, `ret 0x8`) for the matching opposite-winding half-edge `(nVertB -> nVertA)` corresponding to edge `(nFace, nEdge)`, and links both faces symmetrically in the adjacency table.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, preserved in `ebx`): `CMeshAdjacencyBuilder*`:
 *   - `+0x00`: `int32_t m_nFaceCount` (total triangle count)
 *   - `+0x04`: `uint16_t* m_pIndices` (flat triangle vertex index buffer, 3 `uint16_t` entries per face)
 *   - `+0x08`: `SAdjacencyEntry* m_pAdjacency` (array of 24-byte adjacency records: `int32_t m_nAdjFace[3]` at `+0x00`, `int32_t m_nAdjEdge[3]` at `+0x0c`)
 *   - `+0x0c`: `uint32_t* m_pEdgeMask` (3-bit matched-edge bitmask per face; `0x7` indicates all three edges are already linked)
 * - `nFace` (`[esp+0x4]`, held in `ebp`): source triangle index.
 * - `nEdge` (`[esp+0x8]`): source edge index (`0..2`).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `pOtherVerts = &m_pIndices[(nFace + 1) * 3]` and reads the edge endpoints `nVertB = m_pIndices[nFace * 3 + (nEdge + 1) % 3]` and `nVertA = m_pIndices[nFace * 3 + nEdge]` as zero-extended 32-bit integers.
 * 2. Iterates `nOther = nFace + 1 .. m_nFaceCount - 1`, advancing `pOtherVerts += 3` each step. Skips faces whose `m_pEdgeMask[nOther] == 7`.
 * 3. For each candidate edge `nOtherEdge` in `0..2`, checks if `pOtherVerts[nOtherEdge] == nVertB && pOtherVerts[(nOtherEdge + 1) % 3] == nVertA`.
 * 4. On match, writes `(nOther, nOtherEdge)` into `m_pAdjacency[nFace]` at slot `nEdge`, sets bit `1 << nEdge` in `m_pEdgeMask[nFace]`, writes `(nFace, nEdge)` into `m_pAdjacency[nOther]` at slot `nOtherEdge`, sets bit `1 << nOtherEdge` in `m_pEdgeMask[nOther]`, and returns immediately.
 * 
 * Compiler Codegen Notes:
 * - Walking `pOtherVerts = &m_pIndices[(nFace + 1) * 3]` explicitly with `pOtherVerts += 3` and storing `nVertB`/`nVertA` as `int32_t` matches MSVC 7.1's `nFace * 6` CSE cache, `idiv ecx` modulo-3 sequence, and all 94 instructions.
 */

#include "je_common.h"

struct SAdjacencyEntry {
    int32_t m_nAdjFace[3];
    int32_t m_nAdjEdge[3];
};

struct CMeshAdjacencyBuilder {
    int32_t m_nFaceCount;
    uint16_t* m_pIndices;
    SAdjacencyEntry* m_pAdjacency;
    uint32_t* m_pEdgeMask;

    void FindSharedEdge(int32_t nFace, int32_t nEdge);
};

void CMeshAdjacencyBuilder::FindSharedEdge(int32_t nFace, int32_t nEdge) {
    uint16_t* pOtherVerts = &m_pIndices[(nFace + 1) * 3];
    int32_t nVertB = m_pIndices[nFace * 3 + ((nEdge + 1) % 3)];
    int32_t nVertA = m_pIndices[nFace * 3 + nEdge];

    for (int32_t nOther = nFace + 1; nOther < m_nFaceCount; ++nOther, pOtherVerts += 3) {
        if (m_pEdgeMask[nOther] != 7) {
            for (int32_t nOtherEdge = 0; nOtherEdge < 3; ++nOtherEdge) {
                if (pOtherVerts[nOtherEdge] == nVertB &&
                    pOtherVerts[(nOtherEdge + 1) % 3] == nVertA) {
                    m_pAdjacency[nFace].m_nAdjFace[nEdge] = nOther;
                    m_pAdjacency[nFace].m_nAdjEdge[nEdge] = nOtherEdge;
                    m_pEdgeMask[nFace] |= (1 << nEdge);

                    m_pAdjacency[nOther].m_nAdjFace[nOtherEdge] = nFace;
                    m_pAdjacency[nOther].m_nAdjEdge[nOtherEdge] = nEdge;
                    m_pEdgeMask[nOther] |= (1 << nOtherEdge);
                    return;
                }
            }
        }
    }
}
