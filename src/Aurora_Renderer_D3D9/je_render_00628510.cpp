// Function: je_render_00628510
// Address:  0x00628510 (565 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:09:28.011Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00628510
/*
 * Notes:
 * Purpose: Mesh load-time fixup and GPU buffer setup routine in Aurora_Renderer_D3D9.cpp (sub_00628510). It delegates base mesh relocation to sub_00628490, relocates an optional auxiliary table at +0x3c (zeroed if count at +0x40 is 0), creates and populates the D3D9 16-bit index buffer (either unpacking compressed indices from packBase + [mesh+0x118] when numIndices > 0 and handle == -1, or copying raw indices from modelBase + [mesh+0x9c] when handle != -1, logging via OutputDebugStringA if packed count <= 0), resolves a resource pointer at +0xf4 from ID +0xf8 via the global resource manager, and allocates a 64-byte VertexStreamInfo (+0x114) tracking 4 vertex streams across 3 global alignment pools (g_nStreamOffsets[4][3]). Struct offsets on AuroraMesh: +0x3c relocatable offset, +0x40 count, +0x98 numIndices (int32), +0x9c raw index offset, +0xa0 index buffer handle, +0xb4 vertex flag/count, +0xec numVertices (int16), +0xf4 resource ptr, +0xf8 resource ID, +0x114 VertexStreamInfo*, +0x118 packed index offset, +0x11c packed index count. VertexStreamInfo (0x40 B): +0x00 offset[4], +0x10 stride[4], +0x20 size[4], +0x30 pool[4]. ABI & codegen: Uses 3 stack arguments with ret 0xc (callee cleanup, no ECX read) and reuses the dead third stack-arg slot ([esp+0x1c]/[esp+0x2c]) to spill the loop pool index. Wrapping the cdecl index-buffer API calls (005c7e70/005c7f70/005c8040) in small static inline helpers matches MSVC 7.1 scratch register cycling (eax/ecx/edx) across L32-L68, and loading m_nIndexDataOffset into a local before buffer creation reproduces the L58 hoist into edi. Edge cases: Stream entries with stride == 0 set pool[i] = -1; non-aligned global pool cursors are rounded up to the next multiple of stride using unsigned division; stream 2 in pool 1 adds one extra stride of padding when numVertices is odd (numVertices & 1).
 */

#include "je_common.h"
#include <windows.h>
#include <string.h>

struct VertexStreamInfo {
    uint32_t m_nOffset[4];
    uint32_t m_nStride[4];
    uint32_t m_nSize[4];
    int32_t m_nPool[4];
};

struct AuroraMesh {
    uint8_t pad00[0x3c];
    uint32_t m_nField3C;
    int32_t m_nField40;
    uint8_t pad44[0x54];
    int32_t m_nNumIndices;
    uint32_t m_nIndexDataOffset;
    int32_t m_nIndexBufferHandle;
    uint8_t padA4[0x10];
    int32_t m_nFieldB4;
    uint8_t padB8[0x34];
    int16_t m_nNumVertices;
    uint8_t padEE[0x6];
    void* m_pFieldF4;
    int32_t m_nFieldF8;
    uint8_t padFC[0x18];
    VertexStreamInfo* m_pStreamInfo;
    uint32_t m_nPackedIndexOffset;
    int32_t m_nPackedIndexCount;

    void SetIndexBufferHandle(int32_t handle);
};

struct ResourceManager {
    void* LookupResource(int32_t category, int32_t id);
};

extern ResourceManager* g_pResourceManager;
extern uint32_t g_nStreamOffsets[4][3];

extern void __stdcall InitMeshBase(AuroraMesh* mesh, uint32_t modelBase, uint32_t packBase);
extern void __cdecl CreateIndexBuffer(int32_t type, int32_t sizeBytes, int32_t flags, int32_t arg3, int32_t* outHandle);
extern void* __cdecl LockIndexBuffer(int32_t handle, int32_t offset, int32_t size, int32_t flags);
extern void __cdecl UnpackIndices(void* dst, uint32_t srcAddr, int32_t numIndices);
extern void __cdecl UnlockIndexBuffer(int32_t handle);
extern int32_t __cdecl GetStreamPool(AuroraMesh* mesh, int32_t streamIdx);
extern uint32_t __cdecl GetStreamStride(AuroraMesh* mesh, int32_t streamIdx);

static inline void AllocIB(int32_t sizeBytes, int32_t* outHandle) {
    CreateIndexBuffer(1, sizeBytes, 0x40, 0, outHandle);
}
static inline void* MapIB(int32_t handle) {
    return LockIndexBuffer(handle, 0, 0, 0);
}
static inline void UnmapIB(int32_t handle) {
    UnlockIndexBuffer(handle);
}

void __stdcall sub_00628510(AuroraMesh* mesh, uint32_t modelBase, uint32_t packBase) {
    InitMeshBase(mesh, modelBase, packBase);

    if (mesh->m_nField40 != 0) {
        mesh->m_nField3C += modelBase;
    } else {
        mesh->m_nField3C = 0;
    }

    if (mesh->m_nNumIndices > 0 && mesh->m_nIndexBufferHandle == -1) {
        if (mesh->m_nPackedIndexCount > 0) {
            AllocIB(mesh->m_nNumIndices * 2, &mesh->m_nIndexBufferHandle);
            void* dst = MapIB(mesh->m_nIndexBufferHandle);
            UnpackIndices(dst, mesh->m_nPackedIndexOffset + packBase, mesh->m_nNumIndices);
            UnmapIB(mesh->m_nIndexBufferHandle);
            mesh->SetIndexBufferHandle(mesh->m_nIndexBufferHandle);
        } else {
            OutputDebugStringA("Invalid packed index count\n");
        }
    } else if (mesh->m_nIndexBufferHandle != -1) {
        uint32_t srcOff = mesh->m_nIndexDataOffset;
        AllocIB(mesh->m_nNumIndices * 2, &mesh->m_nIndexBufferHandle);
        void* dst = MapIB(mesh->m_nIndexBufferHandle);
        memcpy(dst, (const void*)(modelBase + srcOff), mesh->m_nNumIndices * 2);
        UnmapIB(mesh->m_nIndexBufferHandle);
        mesh->SetIndexBufferHandle(mesh->m_nIndexBufferHandle);
    }

    if (mesh->m_nFieldF8 != -1) {
        mesh->m_pFieldF4 = g_pResourceManager->LookupResource(0, mesh->m_nFieldF8);
    } else {
        mesh->m_pFieldF4 = 0;
    }

    mesh->m_pStreamInfo = 0;
    if (mesh->m_nNumVertices > 0 && mesh->m_nFieldB4 > 0) {
        mesh->m_pStreamInfo = new VertexStreamInfo;
        memset(mesh->m_pStreamInfo, 0, sizeof(VertexStreamInfo));
        for (int32_t i = 0; i < 4; ++i) {
            int32_t pool = GetStreamPool(mesh, i);
            uint32_t stride = GetStreamStride(mesh, i);
            if (stride == 0) {
                mesh->m_pStreamInfo->m_nPool[i] = -1;
            } else {
                uint32_t rem = g_nStreamOffsets[i][pool] % stride;
                if (rem != 0) {
                    g_nStreamOffsets[i][pool] = g_nStreamOffsets[i][pool] - rem + stride;
                }
                mesh->m_pStreamInfo->m_nStride[i] = stride;
                mesh->m_pStreamInfo->m_nOffset[i] = g_nStreamOffsets[i][pool];
                mesh->m_pStreamInfo->m_nSize[i] = mesh->m_nNumVertices * stride;
                mesh->m_pStreamInfo->m_nPool[i] = pool;
                g_nStreamOffsets[i][pool] += mesh->m_nNumVertices * stride;
                if (i == 2 && pool == 1 && (mesh->m_nNumVertices & 1)) {
                    g_nStreamOffsets[i][pool] += stride;
                }
            }
        }
    }
}
