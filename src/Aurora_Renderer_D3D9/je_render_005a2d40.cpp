// Function: je_render_005a2d40
// Address:  0x005a2d40 (304 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:57:01.749Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a2d40
/*
 * Notes:
 * CMeshInstance::AcquireVertexBuffer retrieves a renderable vertex buffer and base byte offset for an Aurora mesh node instance, implementing copy-on-second-acquire semantics so the first consumer reuses the shared static mesh buffer and subsequent consumers receive an independent cloned vertex buffer.
 * 
 * Parameters and key struct offsets:
 * - `this` (`CMeshInstance*`, `ecx`):
 *   - `+0x08`: `CAuroraNode* m_pNode` (node type byte at `+0x4c`, masked with `0x7f`; type `2` identifies a `CMeshNode` with `CVertexStream* m_pVertexStream` at `+0xb4` and D3D vertex buffer pointer `m_pVertexBuffer` at `CVertexStream+0x04`).
 *   - `+0xec`: `int16_t m_nVertexCount`.
 *   - `+0x114`: `CVertexLayout* m_pLayout` (`uint32_t m_nBaseOffset` at `+0x00`, `int32_t m_nStride` at `+0x10`).
 *   - `+0x1a0`: `uint8_t m_bUsePrivateBuffer` (tracks whether the shared vertex buffer has already been handed out).
 * - `ppOutBuffer` (`void**`, `[esp+0x4]`): receives the D3D/renderer vertex buffer handle.
 * - `pOutOffset` (`uint32_t*`, `[esp+0x8]`): receives the byte offset within the buffer (`m_pLayout->m_nBaseOffset` on first acquire, `0` on cloned buffer).
 * 
 * Algorithm and codegen notes:
 * - If `m_bUsePrivateBuffer == 0`, sets it to `1` and returns the shared mesh node's `m_pVertexStream->m_pVertexBuffer` and `m_pLayout->m_nBaseOffset`.
 * - Otherwise, computes `m_nVertexCount * m_pLayout->m_nStride`, allocates a new private vertex buffer (`usage = 0x42`) via `CreateRenderVertexBuffer`, locks the source slice (`flags = 0x10`) and destination buffer (`0, 0, 0`), copies the vertices via intrinsic `memcpy` (`rep movsd; rep movsb`), unlocks both buffers, and outputs `(pNewBuffer, 0)`.
 * - `CAuroraNode::AsMeshNode()` compiles to the branchless `and 0x7f; sub 2; neg; sbb; not; and` sequence. Calling `CVertexStream::Lock` with an inline `GetBuffer()` helper reproduces the exact `esi`/`edi`/`ecx`/`edx` allocation and single-slot `push ecx` stack frame (`&pNewBuffer`).
 */

#include "je_common.h"

extern "C" void* CreateRenderVertexBuffer(int32_t nType, int32_t nByteSize, uint32_t nUsage, int32_t nPool, void* pOutHandle);
extern "C" void* LockRenderVertexBuffer(void* pBuffer, uint32_t nOffset, int32_t nSize, uint32_t nFlags);
extern "C" void UnlockRenderVertexBuffer(void* pBuffer);

class CVertexStream {
public:
    uint32_t m_nField00;
    void* m_pVertexBuffer;

    void* GetBuffer() { return m_pVertexBuffer; }

    void* Lock(uint32_t nOffset, int32_t nSize, uint32_t nFlags) {
        return LockRenderVertexBuffer(GetBuffer(), nOffset, nSize, nFlags);
    }

    void Unlock() {
        UnlockRenderVertexBuffer(m_pVertexBuffer);
    }
};

class CMeshNode;

class CAuroraNode {
public:
    uint8_t m_pad00[0x4c];
    uint8_t m_nNodeType;

    CMeshNode* AsMeshNode() {
        return ((m_nNodeType & 0x7f) == 2) ? (CMeshNode*)this : 0;
    }
};

class CMeshNode : public CAuroraNode {
public:
    uint8_t m_pad4D[0x67];
    CVertexStream* m_pVertexStream;
};

class CVertexLayout {
public:
    uint32_t m_nBaseOffset;
    uint8_t m_pad04[0x0c];
    int32_t m_nStride;
};

class CMeshInstance {
public:
    uint8_t m_pad00[0x08];
    CAuroraNode* m_pNode;
    uint8_t m_pad0C[0xe0];
    int16_t m_nVertexCount;
    uint8_t m_padEE[0x26];
    CVertexLayout* m_pLayout;
    uint8_t m_pad118[0x88];
    uint8_t m_bUsePrivateBuffer;

    void AcquireVertexBuffer(void** ppOutBuffer, uint32_t* pOutOffset);
};

void CMeshInstance::AcquireVertexBuffer(void** ppOutBuffer, uint32_t* pOutOffset) {
    if (m_bUsePrivateBuffer) {
        void* pNewBuffer;
        int32_t nByteSize = m_nVertexCount * m_pLayout->m_nStride;
        pNewBuffer = CreateRenderVertexBuffer(0, nByteSize, 0x42, 0, &pNewBuffer);
        void* pSrc = m_pNode->AsMeshNode()->m_pVertexStream->Lock(
            m_pLayout->m_nBaseOffset,
            m_nVertexCount * m_pLayout->m_nStride,
            0x10);
        void* pDst = LockRenderVertexBuffer(pNewBuffer, 0, 0, 0);
        memcpy(pDst, pSrc, m_nVertexCount * m_pLayout->m_nStride);
        m_pNode->AsMeshNode()->m_pVertexStream->Unlock();
        UnlockRenderVertexBuffer(pNewBuffer);
        *ppOutBuffer = pNewBuffer;
        *pOutOffset = 0;
    } else {
        m_bUsePrivateBuffer = 1;
        *ppOutBuffer = m_pNode->AsMeshNode()->m_pVertexStream->m_pVertexBuffer;
        *pOutOffset = m_pLayout->m_nBaseOffset;
    }
}
