// Function: je_render_00618a10
// Address:  0x00618a10 (296 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:45:09.786Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00618a10
/*
 * Notes:
 * ComputeVertexStride (0x00618A10, 296 bytes, Aurora_Renderer_D3D9.cpp) computes the byte stride of a vertex stream for a given model mesh by summing the per-attribute byte sizes of all vertex attributes present on the mesh that belong to the requested stream.
 * 
 * Parameters & Key Offsets:
 * - pMesh (CModelMesh*, [esp+0xC] -> esi): mesh descriptor.
 *   - +0x00B8 m_nVertexFlags (uint32_t): low 12 bits (0x0FFF) encode the mesh's base vertex attribute presence bitmask.
 *   - HasSkinning (0x0059D150): returns non-zero when the mesh uses skeletal skinning.
 * - nStream (int32_t, [esp+0x14] -> esi): target D3D9 vertex stream index (0..3), or 4 to sum attributes across all streams.
 * - Global tables:
 *   - g_bUseTangentSpace (uint8_t, 0x0076EA62): enables bit 14 (0x4000) when skinning is active.
 *   - g_aVertexAttrTable (SVertexAttrDesc[12], 0x0070C934, 8-byte stride): ordered table of 12 vertex attribute indices (0, 5, 12, 13, 1, 2, 3, 4, 6, 11, 7, 14).
 *   - g_aVertexAttrStream (int32_t[16], 0x0070C8F4): maps each attribute index to its owning stream index.
 *   - g_aVertexAttrSize (int32_t[16], 0x0075F2E4): maps each attribute index to its size in bytes.
 * 
 * Algorithm & Side Effects:
 * 1. Queries bSkinned = pMesh->HasSkinning() and forms nMask = (bSkinned ? 0x3000 : 0) | (pMesh->m_nVertexFlags & 0x0FFF). If bSkinned && g_bUseTangentSpace, sets bit 0x4000.
 * 2. Iterates i = 0..11 over g_aVertexAttrTable[i].m_nAttr; when (nMask & (1 << nAttr)) is non-zero and (g_aVertexAttrStream[nAttr] == nStream || nStream == 4), adds g_aVertexAttrSize[nAttr] to nStride.
 * 3. Returns the accumulated byte stride.
 * 
 * Codegen Details:
 * - MSVC 7.1 compiles (bSkinned ? 0x3000 : 0) branchlessly via neg/sbb/and and automatically unrolls the 12-iteration table loop by 6 (stride 0x30, two iterations against end sentinel 0x0070C99C).
 */

typedef signed int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct SVertexAttrDesc {
    int32_t m_nAttr;
    int32_t m_nExtra;
};

extern uint8_t g_bUseTangentSpace;
extern SVertexAttrDesc g_aVertexAttrTable[12];
extern int32_t g_aVertexAttrStream[16];
extern int32_t g_aVertexAttrSize[16];

class CModelMesh {
public:
    unsigned char m_pad00[0xB8];
    uint32_t m_nVertexFlags;

    int32_t HasSkinning();
};

int32_t ComputeVertexStride(CModelMesh* pMesh, int32_t nStream) {
    int32_t nStride = 0;
    int32_t bSkinned = pMesh->HasSkinning();
    uint32_t nMask = (bSkinned ? 0x3000u : 0u) | (pMesh->m_nVertexFlags & 0xFFFu);
    if (bSkinned && g_bUseTangentSpace) {
        nMask |= 0x4000u;
    }

    for (int32_t i = 0; i < 12; i++) {
        int32_t nAttr = g_aVertexAttrTable[i].m_nAttr;
        if ((nMask & (1u << nAttr)) && (g_aVertexAttrStream[nAttr] == nStream || nStream == 4)) {
            nStride += g_aVertexAttrSize[nAttr];
        }
    }

    return nStride;
}
