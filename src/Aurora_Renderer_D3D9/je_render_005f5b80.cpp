// Function: je_render_005f5b80
// Address:  0x005f5b80 (160 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:29:32.223Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f5b80
/*
 * Notes:
 * Binds all four texture/channel slots for a mesh render pass by invoking `BindMeshTextureSlot` (0x005c87f0) first for slot 0 using the binder's primary texture ID and parameter, and then for slots 1 through 3 using the mesh's slot configuration and context texture table.
 * 
 * Parameters and layout:
 * - `this` (`ecx`): pointer to `CMeshPassBinder`.
 *   - `+0x04`: `CMeshObject* m_pMesh`.
 *   - `+0xb8`: `unsigned int m_nPrimaryTexId` (texture ID for slot 0).
 *   - `+0xbc`: `unsigned int m_nPrimaryParam` (slot-0 parameter).
 * - `CMeshObject`:
 *   - `+0x08`: `CMeshContext* m_pContext` (exposes `GetTextureTable()` at 0x005a2720).
 *   - `+0xec`: `short m_nMeshId` (sign-extended to `int` when passed to `BindMeshTextureSlot`).
 *   - `+0x114`: `CMeshSlotConfig* m_pSlotConfig`, holding `m_aParams[4]` at `+0x00`, `m_aChannels[4]` at `+0x10`, and `m_aOffsets[4]` at `+0x30`.
 * - `CTextureTable`:
 *   - `+0xb4`: `unsigned int* m_pTextureIds`, indexed by `i * 3 + pCfg->m_aOffsets[i]`.
 * 
 * Algorithm and side effects:
 * - Fetches `pTable = m_pMesh->m_pContext->GetTextureTable()`.
 * - Binds slot 0 directly with `(pCfg->m_aChannels[0], 0, m_nPrimaryTexId, m_pMesh->m_nMeshId, m_pMesh, m_nPrimaryParam, 0)`.
 * - Loops `unsigned int i` from `0` to `3`, skipping `i == 0` (`if (i != 0)`) and binding each remaining slot `i` with `(pCfg->m_aChannels[i], 0, pTable->m_pTextureIds[i * 3 + pCfg->m_aOffsets[i]], m_pMesh->m_nMeshId, m_pMesh, pCfg->m_aParams[i], i)`.
 * 
 * Compiler codegen notes:
 * - Using `unsigned int i` produces the exact unsigned loop branch (`cmp esi, 0x20; jb`) after MSVC 7.1 strength-reduces the induction variable into `esi = 0x10 + i * 4`, `ebx = i`, and `ebp = i * 3`. The `pTable` pointer is spilled to the single 4-byte stack slot allocated via `push ecx`.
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
    unsigned char m_pad0c[0xe0];
    short m_nMeshId;
    unsigned char m_padEE[0x26];
    CMeshSlotConfig* m_pSlotConfig;
};

extern void BindMeshTextureSlot(
    unsigned int nChannel,
    int nStage,
    unsigned int nTextureId,
    int nMeshId,
    CMeshObject* pMesh,
    unsigned int nParam,
    int nSlotIndex
);

class CMeshPassBinder {
public:
    unsigned char m_pad00[0x4];
    CMeshObject* m_pMesh;
    unsigned char m_pad08[0xb0];
    unsigned int m_nPrimaryTexId;
    unsigned int m_nPrimaryParam;

    void BindAllTextureSlots();
};

void CMeshPassBinder::BindAllTextureSlots() {
    CMeshObject* pMesh = m_pMesh;
    CTextureTable* pTable = pMesh->m_pContext->GetTextureTable();

    BindMeshTextureSlot(
        pMesh->m_pSlotConfig->m_aChannels[0],
        0,
        m_nPrimaryTexId,
        pMesh->m_nMeshId,
        pMesh,
        m_nPrimaryParam,
        0
    );

    for (unsigned int i = 0; i < 4; ++i) {
        if (i != 0) {
            CMeshSlotConfig* pCfg = pMesh->m_pSlotConfig;
            BindMeshTextureSlot(
                pCfg->m_aChannels[i],
                0,
                pTable->m_pTextureIds[i * 3 + pCfg->m_aOffsets[i]],
                pMesh->m_nMeshId,
                pMesh,
                pCfg->m_aParams[i],
                i
            );
        }
    }
}
