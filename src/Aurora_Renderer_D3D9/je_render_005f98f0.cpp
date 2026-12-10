// Function: je_render_005f98f0
// Address:  0x005f98f0 (401 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:11:38.623Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f98f0
/*
 * Notes:
 * CAurMeshDebugRenderer::RenderVertexNormals (Aurora_Renderer_D3D9.cpp, 0x005f98f0, 401 bytes) renders a debug visualization of per-vertex surface normals for a mesh instance in the Direct3D 9 Aurora renderer.
 * 
 * Parameters & Key Struct Layout:
 * - Implicit `this` (CAurMeshDebugRenderer*) holds `m_pMeshResource` at offset +0x04 (`CMeshResource*`), which contains `m_pBufferOwner` at +0x08 (`CMeshBufferOwner*`).
 * - `CMeshResource::GetGeometryData()` returns a `CMeshGeometryData*` with `m_nVertexStride` at +0xB4, `m_nPosOffset` at +0xBC, `m_nNormalOffset` at +0xC0, `short m_nVertexCount` at +0xEC, and `m_nVertexBaseOffset` at +0xF0.
 * - `CMeshBufferOwner::GetBufferHolder()` returns a `CMeshVertexBufferHolder*` whose D3D9 vertex buffer handle resides at +0xB0.
 * 
 * Algorithm & Side Effects:
 * 1. Queries geometry metadata and allocates a temporary dynamic vertex buffer sized `m_nVertexCount * 32` bytes (2 vertices per normal line segment, 16-byte `SDebugVertex` with `CVector3 m_vPos` + `D3DCOLOR m_nColor`, FVF `0x42`, usage `0x11`).
 * 2. Locks the temporary buffer (`0x2000` discard flag) and the source mesh vertex buffer (`0x10` read-only flag).
 * 3. For each vertex `i` in `[0, m_nVertexCount)`, extracts `vPos` and `vNormal` from the source buffer using `m_nVertexBaseOffset + i * m_nVertexStride + offset`, writing a line segment from `vPos` (opaque red `0xFFFF0000`) to `vPos + vNormal` (opaque white `0xFFFFFFFF`).
 * 4. Unlocks both buffers, draws `m_nVertexCount * 2` vertices as a `D3DPT_LINELIST` (type 1), and releases the temporary buffer.
 * 
 * Modding & Codegen Notes:
 * - Modders debugging custom mesh exports or tangent/normal seams can hook this path or scale `vNormal` to adjust normal-ray lengths and colors.
 * - Compiled under MSVC 7.1 `/O2 /G7`: shrink-wraps `push ebp`/`pop ebp` around the inner vertex loop, strength-reduces the destination vertex pointer to `[ebx + 0x1C]` with stride `0x20`, and uses an inline `GetSourceVertexBuffer()` helper to match the exact prologue and epilogue scratch-register schedule.
 */

#include "je_common.h"

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3 operator+(const CVector3& rhs) const {
        CVector3 r;
        r.x = rhs.x + x;
        r.y = y + rhs.y;
        r.z = z + rhs.z;
        return r;
    }
};

struct SDebugVertex {
    CVector3 m_vPos;
    unsigned int m_nColor;
};

struct CMeshVertexBufferHolder {
    unsigned char m_pad00[0xB0];
    void* m_pVertexBuffer;
};

class CMeshBufferOwner {
public:
    CMeshVertexBufferHolder* GetBufferHolder();
};

struct CMeshGeometryData {
    unsigned char m_pad00[0xB4];
    int m_nVertexStride;
    unsigned char m_padB8[0x04];
    int m_nPosOffset;
    int m_nNormalOffset;
    unsigned char m_padC4[0x28];
    short m_nVertexCount;
    unsigned char m_padEE[0x02];
    int m_nVertexBaseOffset;
};

class CMeshResource {
public:
    unsigned char m_pad00[0x08];
    CMeshBufferOwner* m_pBufferOwner;

    CMeshGeometryData* GetGeometryData();
};

void* __cdecl CreateTempVertexBuffer(int nFlags, int nByteSize, int nFVF, int nUsage, void** ppOutHandle);
void* __cdecl LockVertexBuffer(void* pVB, int nOffset, int nSize, int nLockFlags);
void __cdecl UnlockVertexBuffer(void* pVB);
void __cdecl DrawDebugPrimitives(int nPrimType, void* pVB, int nVertexCount);
void __cdecl ReleaseTempVertexBuffer(void* pVB);

class CAurMeshDebugRenderer {
public:
    unsigned char m_pad00[0x04];
    CMeshResource* m_pMeshResource;

    void* GetSourceVertexBuffer() {
        return m_pMeshResource->m_pBufferOwner->GetBufferHolder()->m_pVertexBuffer;
    }

    void RenderVertexNormals();
};

void CAurMeshDebugRenderer::RenderVertexNormals() {
    CMeshGeometryData* pGeo = m_pMeshResource->GetGeometryData();
    void* pLineVB;
    int nBufSize = pGeo->m_nVertexCount * 32;
    pLineVB = CreateTempVertexBuffer(0, nBufSize, 0x42, 0x11, &pLineVB);
    SDebugVertex* pDst = (SDebugVertex*)LockVertexBuffer(pLineVB, 0, 0, 0x2000);
    unsigned char* pSrc = (unsigned char*)LockVertexBuffer(GetSourceVertexBuffer(), 0, 0, 0x10);
    for (int i = 0; i < pGeo->m_nVertexCount; ++i) {
        CVector3 vPos = *(CVector3*)(pSrc + pGeo->m_nVertexBaseOffset + i * pGeo->m_nVertexStride + pGeo->m_nPosOffset);
        CVector3 vNormal = *(CVector3*)(pSrc + pGeo->m_nVertexBaseOffset + i * pGeo->m_nVertexStride + pGeo->m_nNormalOffset);
        pDst[2 * i].m_nColor = 0xFFFF0000;
        pDst[2 * i].m_vPos = vPos;
        pDst[2 * i + 1].m_nColor = 0xFFFFFFFF;
        pDst[2 * i + 1].m_vPos = vPos + vNormal;
    }
    UnlockVertexBuffer(GetSourceVertexBuffer());
    UnlockVertexBuffer(pLineVB);
    DrawDebugPrimitives(1, pLineVB, pGeo->m_nVertexCount * 2);
    ReleaseTempVertexBuffer(pLineVB);
}
