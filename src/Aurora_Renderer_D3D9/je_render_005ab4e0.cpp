// Function: je_render_005ab4e0
// Address:  0x005ab4e0 (289 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:06:17.195Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ab4e0
/*
 * Notes:
 * CModelNodeCache::ClearAllEntries (0x005AB4E0, 289 bytes, Aurora_Renderer_D3D9.cpp) releases all cached render chunks belonging to mesh scene nodes and all cached texture handles, then frees and resets both backing dynamic arrays to zero length.
 * 
 * Parameters & Key Offsets:
 * - this (CModelNodeCache*, ecx -> esi): model resource cache instance.
 *   - +0x30 m_aSceneNodes (CAuroraArray<CBaseSceneNode*>): +0x30 m_pData, +0x34 m_nLength, +0x38 m_nCapacity.
 *   - +0x3C m_aTextureHandles (CAuroraArray<int32_t>): +0x3C m_pData, +0x40 m_nLength, +0x44 m_nCapacity.
 * - CBaseSceneNode: +0x00 m_nFlags (uint8_t; bits 0..1 == 3 identifies a CMeshSceneNode).
 * - CMeshSceneNode: +0x40 m_aRenderChunks (CAuroraArray<CRenderChunk*>).
 * - Callees: ReleaseRenderChunk (0x00599690, __cdecl), ReleaseTextureHandle (0x005C80A0, __cdecl), free (0x006B2306).
 * 
 * Algorithm & Side Effects:
 * 1. Iterates m_aSceneNodes from 0 to m_nLength - 1, casts each node via inline AsMeshNode() (masking m_nFlags & 3 == 3), and for each render chunk in pMesh->m_aRenderChunks calls ReleaseRenderChunk and nulls the slot.
 * 2. Calls m_aSceneNodes.SetSize(0) to free the backing buffer if non-null and zero m_pData, m_nLength, and m_nCapacity.
 * 3. Iterates m_aTextureHandles, calling ReleaseTextureHandle on each entry and overwriting it with -1 (0xFFFFFFFF).
 * 4. Calls m_aTextureHandles.SetSize(0) to free the handle buffer and reset its length and capacity to zero.
 * 
 * Codegen Details:
 * - The inline ternary ((m_nFlags & 3) == 3) ? (CMeshSceneNode*)this : 0 generates MSVC 7.1's branchless sub/neg/sbb/not/and sequence, and inlined SetSize(0) generates the exact setg/sub/and copy-count idiom and split epilogue on free().
 */

typedef signed int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

extern "C" void free(void* pBlock);

template <class T>
struct CAuroraArray {
    T* m_pData;
    int32_t m_nLength;
    int32_t m_nCapacity;

    void SetSize(int32_t nNewSize) {
        int32_t nOldLen = m_nLength;
        T* pOld = m_pData;
        int32_t nCopy = (nOldLen > nNewSize) ? nNewSize : nOldLen;
        m_nCapacity = nNewSize;
        m_pData = 0;
        for (int32_t i = 0; i < nCopy; i++) {
            m_pData[i] = pOld[i];
        }
        if (pOld) {
            free(pOld);
        }
        m_nLength = nNewSize;
    }
};

struct CRenderChunk;

class CMeshSceneNode {
public:
    uint8_t m_nFlags;
    unsigned char m_pad01[0x3F];
    CAuroraArray<CRenderChunk*> m_aRenderChunks;
};

class CBaseSceneNode {
public:
    uint8_t m_nFlags;

    CMeshSceneNode* AsMeshNode() {
        return ((m_nFlags & 3) == 3) ? (CMeshSceneNode*)this : 0;
    }
};

void ReleaseRenderChunk(CRenderChunk* pChunk);
void ReleaseTextureHandle(int32_t nHandle);

class CModelNodeCache {
public:
    unsigned char m_pad00[0x30];
    CAuroraArray<CBaseSceneNode*> m_aSceneNodes;
    CAuroraArray<int32_t> m_aTextureHandles;

    void ClearAllEntries();
};

void CModelNodeCache::ClearAllEntries() {
    for (int32_t i = 0; i < m_aSceneNodes.m_nLength; i++) {
        CMeshSceneNode* pMesh = m_aSceneNodes.m_pData[i]->AsMeshNode();
        for (int32_t j = 0; j < pMesh->m_aRenderChunks.m_nLength; j++) {
            ReleaseRenderChunk(pMesh->m_aRenderChunks.m_pData[j]);
            pMesh->m_aRenderChunks.m_pData[j] = 0;
        }
    }
    m_aSceneNodes.SetSize(0);

    for (int32_t i = 0; i < m_aTextureHandles.m_nLength; i++) {
        ReleaseTextureHandle(m_aTextureHandles.m_pData[i]);
        m_aTextureHandles.m_pData[i] = -1;
    }
    m_aTextureHandles.SetSize(0);
}
