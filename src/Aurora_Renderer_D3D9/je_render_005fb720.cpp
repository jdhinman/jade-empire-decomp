// Function: je_render_005fb720
// Address:  0x005fb720 (171 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:48:52.730Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005fb720
/*
 * Notes:
 * Iterates over all four texture slots of a mesh stage binder (`CMeshStageBinder::BindActiveSlots`) in the Aurora D3D9 renderer, skipping disabled slots (`nOffset == 2`), caching the resolved texture ID in `g_aBoundTextures[i]`, and binding each active texture slot via `BindMeshTextureSlot` (0x005c87f0).
 * 
 * Parameters and layout:
 * - `this` (`ecx`): pointer to `CMeshStageBinder`, holding `CMeshObject* m_pMesh` at `+0x04`.
 * - `CMeshObject`:
 *   - `+0x08`: `CMeshContext* m_pContext`, whose `GetTextureTable()` (0x005a2720) returns a `CTextureTable*` containing `unsigned int* m_pTextureIds` at `+0xb4`.
 *   - `+0xb8`: `unsigned int m_nStage` passed as the stage argument to `BindMeshTextureSlot`.
 *   - `+0xec`: `short m_nMeshId` (sign-extended to `int`).
 *   - `+0x114`: `CMeshSlotConfig* m_pSlotConfig`, holding `m_aParams[4]` (`+0x00`), `m_aChannels[4]` (`+0x10`), and `m_aOffsets[4]` (`+0x30`).
 * - `g_aBoundTextures[4]` (0x0075ed8c): global cache of bound texture IDs per slot.
 * 
 * Algorithm and side effects:
 * - Retrieves `pTexIds = m_pMesh->m_pContext->GetTextureTable()->m_pTextureIds`.
 * - For `i = 0..3`, reads `nOffset = pMesh->m_pSlotConfig->m_aOffsets[i]`. When `nOffset != 2`, computes `nTexId = pTexIds[i * 3 + nOffset]`, stores `g_aBoundTextures[i] = nTexId`, and calls `BindMeshTextureSlot(pCfg->m_aChannels[i], pMesh->m_nStage, nTexId, pMesh->m_nMeshId, pMesh, pCfg->m_aParams[i], i)`.
 * 
 * Compiler codegen notes:
 * - MSVC 7.1 strength-reduces the shared index across `g_aBoundTextures[i]`, `m_aOffsets[i]`, and `m_aChannels[i]` by precomputing `(0x30 - g_aBoundTextures)` and `(0x10 - g_aBoundTextures)` before the loop, spilling `pTexIds` and the offset delta into the 8-byte stack frame (`sub esp, 0x8`).
 */

struct CTextureTable {
    unsigned char m_pad00[0xb4];
    unsigned int* m_pTextureIds;
};

struct CMeshSlotConfig {
    unsigned int m_aParams[4];
    unsigned int m_aChannels[4];
    unsigned char m_pad20[0x10];
    int m_aOffsets[4];
};

struct CMeshContext {
    CTextureTable* GetTextureTable();
};

struct CMeshObject {
    unsigned char m_pad00[0x8];
    CMeshContext* m_pContext;
    unsigned char m_pad0c[0xac];
    unsigned int m_nStage;
    unsigned char m_padbc[0x30];
    short m_nMeshId;
    unsigned char m_padEE[0x26];
    CMeshSlotConfig* m_pSlotConfig;
};

extern unsigned int g_aBoundTextures[4];

extern void BindMeshTextureSlot(
    unsigned int nChannel,
    unsigned int nStage,
    unsigned int nTextureId,
    int nMeshId,
    CMeshObject* pMesh,
    unsigned int nParam,
    int nSlotIndex
);

class CMeshStageBinder {
public:
    unsigned char m_pad00[0x4];
    CMeshObject* m_pMesh;

    void BindActiveSlots();
};

void CMeshStageBinder::BindActiveSlots() {
    CMeshObject* pMesh = m_pMesh;
    unsigned int* pTexIds = pMesh->m_pContext->GetTextureTable()->m_pTextureIds;

    for (int i = 0; i < 4; ++i) {
        int nOffset = pMesh->m_pSlotConfig->m_aOffsets[i];
        if (nOffset != 2) {
            unsigned int nTexId = pTexIds[i * 3 + nOffset];
            g_aBoundTextures[i] = nTexId;
            BindMeshTextureSlot(
                pMesh->m_pSlotConfig->m_aChannels[i],
                pMesh->m_nStage,
                nTexId,
                pMesh->m_nMeshId,
                pMesh,
                pMesh->m_pSlotConfig->m_aParams[i],
                i
            );
        }
    }
}
