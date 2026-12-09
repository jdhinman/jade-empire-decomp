// Function: je_render_005b6330
// Address:  0x005b6330 (233 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:53:40.029Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b6330
/*
 * Notes:
 * Role / Subsystem:
 * `CModelInstance::CleanupResources` tears down a rendered model instance in `Aurora_Renderer_D3D9.cpp`, unregistering it from the active model list, decrementing its shared mesh reference count, accounting for freed part and vertex memory in the global tracker, unlinking and destroying all render parts, deleting its scratch buffer, and releasing its skeleton instance.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): pointer to `CModelInstance` (0 stack args, `__thiscall`):
 *   - `+0x28`: `CSkeletonInstance* m_pSkeleton` (tail-calls `Release()` at `0x005AB830`).
 *   - `+0x58`: `CRenderPart** m_ppParts`, `+0x5C`: `uint32_t m_nNumParts`.
 *   - `+0x64`: `CSharedMesh* m_pSharedMesh` (`m_nRefCount` at `+0x54`, destroyed via `0x005B4F70` when zero).
 *   - `+0xB4`: `uint8_t* m_pScratchBuffer` (freed via `operator delete` at `0x006B2306`).
 * - `CRenderPart` (0x8C bytes): `+0x00` `cdecl` destructor callback `m_pfnDestroy(CRenderPart*)`, `+0x28` `CMeshNode* m_pNode` (`m_nFlags` at `+0x00`), `+0x80` `uint32_t m_nNumVertices`.
 * - Global `g_nTrackedModelBytes` (`0x007ED6B0`): running renderer memory accounting counter.
 * - Callees: `UnregisterModelInstance` (`0x005B8AE0`), `DestroySharedMesh` (`0x005B4F70`), `UnlinkMeshNode` (`0x0061D660`).
 * 
 * Algorithm & Compiler Codegen:
 * Subtracts `nCount * 4` and `m_nNumParts * 0x8C` (strength-reduced to `(-35 * N) * 4`) from `g_nTrackedModelBytes`, then iterates `nCount` downward, subtracting `m_nNumVertices * 40` (`(-5 * V) * 8`), performing a branchless flag-masked downcast `((m_nFlags & 0x40001) == 0x40001) ? pNode : NULL` for `UnlinkMeshNode`, and invoking `m_pfnDestroy`. Caching `pMesh` and inlining the `pNode` expression yields the exact `eax/ecx` register phase and 79/79 `/G7` match.
 */

#include "je_common.h"

struct CSharedMesh {
    uint8_t m_pad00[0x54];
    int32_t m_nRefCount;
};

struct CMeshNode {
    uint32_t m_nFlags;
};

struct CRenderPart {
    void (*m_pfnDestroy)(CRenderPart* pPart);
    uint8_t m_pad04[0x24];
    CMeshNode* m_pNode;
    uint8_t m_pad2C[0x54];
    uint32_t m_nNumVertices;
    uint8_t m_pad84[0x8];
};

struct CSkeletonInstance {
    void Release();
};

struct CModelInstance;

extern void UnregisterModelInstance(CModelInstance* pModel);
extern void DestroySharedMesh(CSharedMesh* pMesh);
extern void UnlinkMeshNode(CMeshNode* pNode, int32_t nSlot);
extern int32_t g_nTrackedModelBytes;

struct CModelInstance {
    uint8_t m_pad00[0x28];
    CSkeletonInstance* m_pSkeleton;
    uint8_t m_pad2C[0x2C];
    CRenderPart** m_ppParts;
    uint32_t m_nNumParts;
    uint8_t m_pad60[0x4];
    CSharedMesh* m_pSharedMesh;
    uint8_t m_pad68[0x4C];
    uint8_t* m_pScratchBuffer;

    void CleanupResources();
};

void CModelInstance::CleanupResources() {
    UnregisterModelInstance(this);

    CSharedMesh* pMesh = m_pSharedMesh;
    if (pMesh) {
        if (--pMesh->m_nRefCount == 0) {
            DestroySharedMesh(pMesh);
        }
        m_pSharedMesh = 0;
    }

    uint32_t nCount = m_nNumParts;
    g_nTrackedModelBytes -= nCount * 4;
    g_nTrackedModelBytes -= m_nNumParts * 0x8C;

    while (nCount != 0) {
        --nCount;
        g_nTrackedModelBytes -= m_ppParts[nCount]->m_nNumVertices * 40;
        UnlinkMeshNode(((m_ppParts[nCount]->m_pNode->m_nFlags & 0x40001) == 0x40001) ? m_ppParts[nCount]->m_pNode : 0, -1);
        m_ppParts[nCount]->m_pfnDestroy(m_ppParts[nCount]);
    }

    if (m_pScratchBuffer) {
        delete m_pScratchBuffer;
        m_pScratchBuffer = 0;
    }

    if (m_pSkeleton) {
        m_pSkeleton->Release();
    }
}
