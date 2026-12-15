// Function: je_render_005a2c70
// Address:  0x005a2c70 (97 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:56:12.232Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a2c70
/*
 * Notes:
 * Tears down an Aurora D3D9 render mesh resource and releases its backing buffers, handle-pool registration, and child sub-mesh objects (CRenderMesh::Destroy, __thiscall, 0 stack arguments, ret).
 * 
 * Parameters & Struct Layout:
 * - this (ECX -> EDI): CRenderMesh* instance being destroyed.
 * - m_ppSubMeshes (offset 0x2c): Pointer array of CRenderSubMesh* child draw/material nodes.
 * - m_nSubMeshCount (offset 0x30): Unsigned count of child entries in m_ppSubMeshes.
 * - m_pVertexHandle (offset 0xf4): Resource pool handle registered with g_pRenderHandlePool (global at 0x79bb88).
 * - m_pGeometryData (offset 0x114): Optional heap-allocated geometry buffer freed via CRT free/operator delete.
 * - g_nActiveRenderMeshCount (global at 0x76ed1c): Global live render-mesh instance counter decremented on teardown.
 * 
 * Algorithm & Side Effects:
 * 1. If m_pGeometryData is non-null, frees it via FreeMemory (CRT free) and clears m_pGeometryData to null.
 * 2. Calls g_pRenderHandlePool->ReleaseHandle(m_pVertexHandle) unconditionally (the pool routine itself guards against null handles) and clears m_pVertexHandle to null.
 * 3. Iterates backward over m_ppSubMeshes from m_nSubMeshCount - 1 down to 0, invoking Release() on each child sub-mesh pointer.
 * 4. Decrements g_nActiveRenderMeshCount by 1.
 * 
 * Compiler Codegen Notes:
 * Compiled with MSVC 7.1 /G7 (Pentium 4 tuning), which lowers decrements to sub reg/mem, 1 rather than dec. Using an unsigned countdown while (i != 0) { --i; ... } keeps the loop counter in ESI with higher loop register priority than this in EDI, producing the exact push esi; push edi; mov edi, ecx prologue and [ecx+esi*4-4] addressing.
 */

#include "je_common.h"

extern "C" void FreeMemory(void* pBlock);

struct CRenderSubMesh {
    void Release();
};

struct CRenderHandlePool {
    void ReleaseHandle(void* pHandle);
};

extern CRenderHandlePool* g_pRenderHandlePool;
extern int g_nActiveRenderMeshCount;

class CRenderMesh {
public:
    unsigned char m_pad00[0x2c];
    CRenderSubMesh** m_ppSubMeshes;
    unsigned int m_nSubMeshCount;
    unsigned char m_pad34[0xc0];
    void* m_pVertexHandle;
    unsigned char m_padf8[0x1c];
    void* m_pGeometryData;

    void Destroy();
};

void CRenderMesh::Destroy() {
    if (m_pGeometryData != 0) {
        FreeMemory(m_pGeometryData);
        m_pGeometryData = 0;
    }

    g_pRenderHandlePool->ReleaseHandle(m_pVertexHandle);
    m_pVertexHandle = 0;

    unsigned int i = m_nSubMeshCount;
    while (i != 0) {
        --i;
        m_ppSubMeshes[i]->Release();
    }

    --g_nActiveRenderMeshCount;
}
