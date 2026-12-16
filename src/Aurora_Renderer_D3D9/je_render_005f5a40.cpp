// Function: je_render_005f5a40
// Address:  0x005f5a40 (305 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:37:40.802Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f5a40
/*
 * Notes:
 * Aurora D3D9 Renderer (`Aurora_Renderer_D3D9.cpp`, VA 0x005f5a40, 305 bytes): `CSkinMeshNode::RenderSkinnedMesh` uploads CPU-skinned vertex positions and normals into a locked D3D9 vertex buffer slice and dispatches the indexed mesh draw batch.
 * 
 * Calling convention & ABI: MSVC x86 `__thiscall` (`this` in `ecx`, 0 stack arguments, plain `ret` via tail-call jump to `PostRender`). Allocates a 0x10-byte local stack frame (`sub esp, 0x10`) holding four 32-bit slots: locked vertex buffer pointer (`pDst`), loop counter (`i`), running vertex byte offset (`i * nStride`), and cached vertex stride (`nStride`).
 * 
 * Class & struct layouts:
 * - `CSkinMeshNode` (`this`): `+0x00` vtable (`+0xd8` `PreRender()`, `+0xe0` `PostRender()`), `+0x04` `CMeshData* m_pMesh`, `+0x80` `CVector* m_pSkinnedPositions`, `+0x84` `CVector* m_pSkinnedNormals`, `+0xb8` `void* m_pVertexBuffer`, `+0xbc` `uint32_t m_nVertexOffset`.
 * - `CMeshData`: `+0x98` `int32_t m_nIndexCount`, `+0xa0` `uint32_t m_nDrawFlags` (index token/flags), `+0xa4` `void* m_pIndexBuffer`, `+0xbc` `uint32_t m_nPosOffset`, `+0xc0` `uint32_t m_nNormOffset`, `+0xec` `int16_t m_nVertexCount`, `+0x114` `CVertexLayout* m_pLayout` (`+0x10` `int32_t m_nStride`).
 * 
 * Callees & data flow: Calls `LockD3DVertexBuffer` (`0x005c7f70`) with flags `0x1000` (`D3DLOCK_DISCARD`), copies each vertex's 12-byte position and 12-byte normal via `memcpy` into `pDst + offset + i * nStride`, releases the buffer with `UnlockD3DVertexBuffer` (`0x005c8040`), invokes virtual `PreRender()` (`+0xd8`), draws via `DrawRenderIndexBuffer` (`0x005cb6e0`), increments `g_nRenderedTriangles` by `m_nIndexCount / 3` (signed magic multiply `0x55555556`), and tail-calls `PostRender()` (`+0xe0`). If `m_nVertexCount <= 0`, the copy loop is skipped while lock/unlock and draw still run.
 * 
 * MSVC .NET 2003 (`/O2 /Ob2 /Oi /Oy /GS /EHsc`) codegen rationale: Capturing `nOffset = m_nVertexOffset` before `nStride = pMesh->m_pLayout->m_nStride` occupies `ecx` for `nOffset`, forcing `nStride` into `edx`; capturing `pBuf = m_pVertexBuffer` after `nByteSize = pMesh->m_nVertexCount * nStride` forces `edx` to spill to `[esp+0x20]` immediately after `push eax` so `pBuf` reuses `edx`, matching all 92 instructions at 100% with zero stack delta.
 */

#include "je_common.h"

struct CVector {
    float x;
    float y;
    float z;
};

extern "C" void* LockRenderVertexBuffer(void* pBuffer, uint32_t nOffset, int32_t nSize, uint32_t nFlags);
extern "C" void UnlockRenderVertexBuffer(void* pBuffer);
extern "C" void DrawRenderIndexBuffer(void* pIndexBuffer, int32_t nIndexCount, int32_t nBaseVertex, uint32_t nDrawFlags);

extern int32_t g_nRenderedTriangles;

class CVertexLayout {
public:
    uint8_t m_pad00[0x10];
    int32_t m_nStride;
};

class CMeshData {
public:
    uint8_t m_pad00[0x98];
    int32_t m_nIndexCount;
    uint32_t m_nField9C;
    uint32_t m_nDrawFlags;
    void* m_pIndexBuffer;
    uint8_t m_padA8[0x14];
    uint32_t m_nPosOffset;
    uint32_t m_nNormOffset;
    uint8_t m_padC4[0x28];
    int16_t m_nVertexCount;
    uint8_t m_padEE[0x26];
    CVertexLayout* m_pLayout;
};

class CSkinMeshNode {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {} virtual void V03() {}
    virtual void V04() {} virtual void V05() {} virtual void V06() {} virtual void V07() {}
    virtual void V08() {} virtual void V09() {} virtual void V0A() {} virtual void V0B() {}
    virtual void V0C() {} virtual void V0D() {} virtual void V0E() {} virtual void V0F() {}
    virtual void V10() {} virtual void V11() {} virtual void V12() {} virtual void V13() {}
    virtual void V14() {} virtual void V15() {} virtual void V16() {} virtual void V17() {}
    virtual void V18() {} virtual void V19() {} virtual void V1A() {} virtual void V1B() {}
    virtual void V1C() {} virtual void V1D() {} virtual void V1E() {} virtual void V1F() {}
    virtual void V20() {} virtual void V21() {} virtual void V22() {} virtual void V23() {}
    virtual void V24() {} virtual void V25() {} virtual void V26() {} virtual void V27() {}
    virtual void V28() {} virtual void V29() {} virtual void V2A() {} virtual void V2B() {}
    virtual void V2C() {} virtual void V2D() {} virtual void V2E() {} virtual void V2F() {}
    virtual void V30() {} virtual void V31() {} virtual void V32() {} virtual void V33() {}
    virtual void V34() {} virtual void V35() {}
    virtual void PreRender() {}
    virtual void V37() {}
    virtual void PostRender() {}

    CMeshData* m_pMesh;
    uint8_t m_pad08[0x78];
    CVector* m_pSkinnedPositions;
    CVector* m_pSkinnedNormals;
    uint8_t m_pad88[0x30];
    void* m_pVertexBuffer;
    uint32_t m_nVertexOffset;

    void RenderSkinnedMesh();
};

void CSkinMeshNode::RenderSkinnedMesh() {
    CMeshData* pMesh = m_pMesh;
    uint32_t nOffset = m_nVertexOffset;
    int32_t nStride = pMesh->m_pLayout->m_nStride;
    int32_t nByteSize = pMesh->m_nVertexCount * nStride;
    void* pBuf = m_pVertexBuffer;
    uint8_t* pDst = (uint8_t*)LockRenderVertexBuffer(pBuf, nOffset, nByteSize, 0x1000);

    for (int32_t i = 0; i < pMesh->m_nVertexCount; i++) {
        CVector* pPos = &m_pSkinnedPositions[i];
        CVector* pNorm = &m_pSkinnedNormals[i];
        memcpy(pDst + pMesh->m_nPosOffset + i * nStride, pPos, sizeof(CVector));
        memcpy(pDst + pMesh->m_nNormOffset + i * nStride, pNorm, sizeof(CVector));
    }

    UnlockRenderVertexBuffer(m_pVertexBuffer);
    PreRender();
    DrawRenderIndexBuffer(pMesh->m_pIndexBuffer, pMesh->m_nIndexCount, 0, pMesh->m_nDrawFlags);
    g_nRenderedTriangles += pMesh->m_nIndexCount / 3;
    PostRender();
}
