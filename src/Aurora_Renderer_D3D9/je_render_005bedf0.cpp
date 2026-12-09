// Function: je_render_005bedf0
// Address:  0x005bedf0 (237 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:09:50.291Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005bedf0
/*
 * Notes:
 * CRenderMeshState::CopyFrom (VA 0x005bedf0, Aurora_Renderer_D3D9.cpp) performs a full deep copy of a renderer mesh state block from another CRenderMeshState instance into the receiver.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): destination CRenderMeshState object.
 * - pSrc ([esp+4]): source const CRenderMeshState* to copy from.
 * - +0x00 (uint32_t m_nFlags), +0x04 (uint32_t m_nMaterialId): header state words.
 * - +0x08, +0x48, +0x88, +0xC8 (four Matrix4, 64 bytes each): transform matrices copied as 16-dword POD blocks.
 * - +0x108 (uint32_t m_nBlendMode), +0x10C (uint8_t m_bEnabled), +0x110 (uint32_t m_nSortKey): trailing render-state metadata.
 * - +0x114 (CRenderPassElementList m_aElements): pointer array (m_ppElements at +0x114, int32_t m_nCount at +0x118, capacity at +0x11C) of heap-allocated 156-byte (0x9C) SRenderPassElement entries.
 * 
 * Algorithm & Side Effects:
 * 1. Calls Clear() (0x005b8b70) to release any existing pass elements and reset the receiver.
 * 2. Copies the five scalar metadata fields and then the four 4x4 transform matrices via rep movsd (0x10 dwords each).
 * 3. Calls m_aElements.Allocate(nCount) (0x0059a2d0) and assigns m_aElements.m_nCount = nCount via inline SetSize().
 * 4. Iterates i from 0 to m_aElements.m_nCount - 1, allocating each SRenderPassElement via operator new(0x9C) (0x006b27aa) and copy-constructing from *pSrc->m_aElements.m_ppElements[i] (0x27-dword rep movsd when non-null, else storing null).
 * 
 * Edge Cases & Codegen:
 * If nCount <= 0, the allocation loop is skipped cleanly. MSVC 7.1 (/O2 /G7) reuses the dead pSrc stack slot [esp+0x14] to preserve the loop counter across rep movsd clobbering ESI and omits SEH because SRenderPassElement has a trivial copy and no destructor.
 */

#include "je_common.h"

struct SRenderPassElement {
    uint32_t m_aWords[0x27];
};

struct CRenderPassElementList {
    SRenderPassElement** m_ppElements;
    int32_t m_nCount;
    int32_t m_nCapacity;

    void Allocate(int32_t nCount);

    void SetSize(int32_t nCount) {
        Allocate(nCount);
        m_nCount = nCount;
    }
};

class CRenderMeshState {
public:
    uint32_t m_nFlags;
    uint32_t m_nMaterialId;
    Matrix4 m_mTransform0;
    Matrix4 m_mTransform1;
    Matrix4 m_mTransform2;
    Matrix4 m_mTransform3;
    uint32_t m_nBlendMode;
    uint8_t m_bEnabled;
    uint8_t m_pad10D[3];
    uint32_t m_nSortKey;
    CRenderPassElementList m_aElements;

    void Clear();
    void CopyFrom(const CRenderMeshState* pSrc);
};

void CRenderMeshState::CopyFrom(const CRenderMeshState* pSrc) {
    Clear();

    m_nFlags = pSrc->m_nFlags;
    m_nMaterialId = pSrc->m_nMaterialId;
    m_nBlendMode = pSrc->m_nBlendMode;
    m_bEnabled = pSrc->m_bEnabled;
    m_nSortKey = pSrc->m_nSortKey;

    m_mTransform0 = pSrc->m_mTransform0;
    m_mTransform1 = pSrc->m_mTransform1;
    m_mTransform2 = pSrc->m_mTransform2;
    m_mTransform3 = pSrc->m_mTransform3;

    m_aElements.SetSize(pSrc->m_aElements.m_nCount);

    for (int32_t i = 0; i < m_aElements.m_nCount; ++i) {
        m_aElements.m_ppElements[i] = new SRenderPassElement(*pSrc->m_aElements.m_ppElements[i]);
    }
}
