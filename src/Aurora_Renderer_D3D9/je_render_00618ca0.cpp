// Function: je_render_00618ca0
// Address:  0x00618ca0 (188 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:45:50.480Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00618ca0
/*
 * Notes:
 * Aligns the running byte offsets of all four vertex stream pools for a mesh header according to each stream's required stride, recording added padding bytes and latching the mesh's base vertex index.
 * 
 * Subsystem & Role:
 * Part of the rendering vertex-buffer packing/streaming subsystem (`AlignVertexStreamsForMesh`). Advances global stream offset tables (`g_aVertexStreamOffsets[4][3]` at `0x7ed6d0`) to stride boundaries and accumulates alignment waste in `g_aVertexStreamPadding[4][3]` (`0x7ed700`).
 * 
 * Parameters & Struct Offsets:
 * - `pMesh`: `CRenderMeshHeader*` containing:
 *   - `+0xf0`: `int m_nBaseVertexIndex` (output field written from `*m_pIndexPointer`)
 *   - `+0x114`: `int* m_pIndexPointer`
 *   - Methods: `IsDynamicMesh()` (`0x59d150`), `IsSkinnedMesh()` (`0x59d0e0`), `HasMorphTargets()` (`0x59de60`).
 * - Globals: `g_bUseDynamicStreamPool` (`0x76ea62`), `g_aVertexStreamOffsets[4][3]` (`0x7ed6d0`), `g_aVertexStreamPadding[4][3]` (`0x7ed700`).
 * 
 * Algorithm & Side Effects:
 * 1. Loops `nStream` from `0` to `3`:
 *    - Selects stream pool index `nPool`: `2` if dynamic mesh, dynamic pool enabled, and `nStream` is `0` or `1`; else `1` if skinned mesh and `nStream == 0`, or morph-target mesh and `nStream == 2`; else `0`.
 *    - Calls `GetMeshStreamStride(pMesh, nStream)` (`0x618a10`). If non-zero, computes `nRem = offset % nStride`; when `nRem != 0`, adds `nPad = nStride - nRem` to both `g_aVertexStreamPadding[nStream][nPool]` and `g_aVertexStreamOffsets[nStream][nPool]`.
 * 2. Copies `*pMesh->m_pIndexPointer` into `pMesh->m_nBaseVertexIndex`.
 * 
 * Edge Cases & Invariants:
 * - Zero stride streams skip the modulo/division safely without dividing by zero.
 * 
 * Compiler Codegen:
 * MSVC 7.1 computes the 2D array index `(nStream * 3 + nPool) * 4` via `lea ecx, [ebx+edi*2]; add ecx, edi; add ecx, ecx; add ecx, ecx` and uses unsigned `div esi` for the stride remainder.
 */

extern unsigned char g_bUseDynamicStreamPool;
extern unsigned int g_aVertexStreamOffsets[4][3];
extern unsigned int g_aVertexStreamPadding[4][3];

class CRenderMeshHeader {
public:
    unsigned char m_pad00[0xf0];
    int m_nBaseVertexIndex;
    unsigned char m_padF4[0x20];
    int* m_pIndexPointer;

    int IsDynamicMesh();
    int IsSkinnedMesh();
    bool HasMorphTargets();
};

unsigned int GetMeshStreamStride(CRenderMeshHeader* pMesh, int nStreamIndex);

void AlignVertexStreamsForMesh(CRenderMeshHeader* pMesh) {
    for (int nStream = 0; nStream < 4; ++nStream) {
        int nPool;
        if (pMesh->IsDynamicMesh() && g_bUseDynamicStreamPool && (nStream == 0 || nStream == 1)) {
            nPool = 2;
        } else if (pMesh->IsSkinnedMesh() && nStream == 0) {
            nPool = 1;
        } else if (pMesh->HasMorphTargets() && nStream == 2) {
            nPool = 1;
        } else {
            nPool = 0;
        }

        unsigned int nStride = GetMeshStreamStride(pMesh, nStream);
        if (nStride != 0) {
            unsigned int nRem = g_aVertexStreamOffsets[nStream][nPool] % nStride;
            if (nRem != 0) {
                unsigned int nPad = nStride - nRem;
                g_aVertexStreamPadding[nStream][nPool] += nPad;
                g_aVertexStreamOffsets[nStream][nPool] += nPad;
            }
        }
    }
    pMesh->m_nBaseVertexIndex = *pMesh->m_pIndexPointer;
}
