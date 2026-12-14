// Function: je_render_00626c70
// Address:  0x00626c70 (494 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:51:14.122Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00626c70
/*
 * Notes:
 * CAurMesh::BuildIndexBuffer constructs and populates the Direct3D 16-bit hardware index buffer for an Aurora trimesh, optionally running triangle stripification and vertex-cache cost evaluation to choose between a triangle list and a triangle strip.
 * 
 * Parameters and key fields:
 * - this+0x3c (m_pFaces): array of 0x1c-byte CMeshFace records (three 16-bit vertex indices at +0x14..+0x18).
 * - this+0x40 (m_nFaceCount): number of triangles in the mesh.
 * - this+0x98 (m_nIndexCount): final index count stored after optional stripification.
 * - this+0x9c (m_nStartIndex): reset to 0.
 * - this+0xa0 (m_pIndexBuffer): opaque GPU index buffer handle allocated via CreateIndexBuffer.
 * - this+0xa4 (m_nPrimType): primitive topology (3 = triangle list, 4 = triangle strip).
 * - g_bEnableStripify: global byte toggle enabling stripification and vertex-cache comparison.
 * 
 * Algorithm and side effects:
 * 1. If g_bEnableStripify is non-zero, calls InitStripifier().
 * 2. Allocates a temporary 16-bit index array of m_nFaceCount * 3 entries and copies the three vertex indices from each face.
 * 3. When g_bEnableStripify is enabled, calls StripifyTriangles to generate a candidate strip, evaluates both list (type 3) and strip (type 4) with a 15-entry vertex cache simulator (EvaluateVertexCache), and adopts the strip if nStripScore <= nListScore + 3 and nStripCount < (unsigned int)(int)(nIndexCount * 0.95f), replacing the index buffer via malloc + memcpy before freeing the strip buffer.
 * 4. Stores m_nIndexCount, m_nStartIndex = 0, and m_nPrimType, allocates the GPU buffer via CreateIndexBuffer(1, nByteSize, 2, 0, &m_pIndexBuffer), locks it with flag 0x2000 (D3DLOCK_DISCARD), copies all 16-bit indices, unlocks, and frees the temporary array.
 * 
 * Compiler codegen notes:
 * Using a nested for (int j = 0; j < 3; ++j) loop causes MSVC 7.1 (/G7) to unroll with a +0x16 induction variable bias (-2, 0, +2), and caching m_pIndexBuffer in a local void* shifts scratch register coloring so eax/ecx match LockIndexBuffer/UnlockIndexBuffer.
 */

#include <stdlib.h>
#include <string.h>

struct CMeshFace {
    unsigned char m_pad00[0x14];
    unsigned short m_nVert[3];
    unsigned char m_pad1a[0x2];
};

extern unsigned char g_bEnableStripify;

extern "C" {
    void __cdecl InitStripifier();
    void __cdecl StripifyTriangles(int nFaceCount, unsigned short* pIndices, unsigned int* pOutCount, unsigned short** ppOutIndices, int nFlags);
    int __cdecl EvaluateVertexCache(unsigned short* pIndices, int nCount, int nPrimType, int nCacheSize, int nFlags);
    void __cdecl CreateIndexBuffer(int nType, int nByteSize, int nFormat, int nPool, void** ppBuffer);
    void* __cdecl LockIndexBuffer(void* pBuffer, int nOffset, int nSize, int nFlags);
    void __cdecl UnlockIndexBuffer(void* pBuffer);
}

struct CAurMesh {
    unsigned char m_pad00[0x3c];
    CMeshFace* m_pFaces;            // +0x3c
    int m_nFaceCount;               // +0x40
    unsigned char m_pad44[0x54];
    int m_nIndexCount;              // +0x98
    int m_nStartIndex;              // +0x9c
    void* m_pIndexBuffer;           // +0xa0
    int m_nPrimType;                // +0xa4

    void BuildIndexBuffer();
};

void CAurMesh::BuildIndexBuffer() {
    if (g_bEnableStripify != 0) {
        InitStripifier();
    }

    int nPrimType = 3;
    int nIndexCount = m_nFaceCount * 3;
    int nByteSize = nIndexCount * 2;
    unsigned short* pIndices = (unsigned short*)malloc(nByteSize);

    for (int i = 0; i < m_nFaceCount; ++i) {
        for (int j = 0; j < 3; ++j) {
            pIndices[(unsigned short)(i * 3 + j)] = m_pFaces[i].m_nVert[j];
        }
    }

    if (g_bEnableStripify != 0) {
        unsigned int nStripCount;
        unsigned short* pStripIndices;
        StripifyTriangles(m_nFaceCount, pIndices, &nStripCount, &pStripIndices, 0);

        int nListScore = EvaluateVertexCache(pIndices, nIndexCount, 3, 15, 0);
        int nStripScore = EvaluateVertexCache(pStripIndices, nStripCount, 4, 15, 0);

        if (nStripScore <= nListScore + 3 && nStripCount < (unsigned int)(int)(nIndexCount * 0.95f)) {
            nPrimType = 4;
            free(pIndices);
            nIndexCount = nStripCount;
            nByteSize = nStripCount * 2;
            pIndices = (unsigned short*)malloc(nByteSize);
            memcpy(pIndices, pStripIndices, nStripCount * 2);
        }
        free(pStripIndices);
    }

    m_nIndexCount = nIndexCount;
    m_nStartIndex = 0;
    m_nPrimType = nPrimType;
    CreateIndexBuffer(1, nByteSize, 2, 0, &m_pIndexBuffer);

    void* pBuf = m_pIndexBuffer;
    unsigned short* pDest = (unsigned short*)LockIndexBuffer(pBuf, 0, 0, 0x2000);
    for (int i = 0; i < m_nIndexCount; ++i) {
        pDest[i] = pIndices[i];
    }

    UnlockIndexBuffer(m_pIndexBuffer);
    free(pIndices);
}
