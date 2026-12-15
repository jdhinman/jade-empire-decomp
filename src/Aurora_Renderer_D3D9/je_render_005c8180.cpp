// Function: je_render_005c8180
// Address:  0x005c8180 (335 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:33:42.139Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c8180
/*
 * Notes:
 * BindQuadIndexBuffer(int32_t nQuadCount) (VA 0x005c8180, 335 bytes, __cdecl) ensures the shared D3D9 quad index buffer is allocated to at least nQuadCount quads, populates its 16-bit triangle-list indices if newly created or grown, and binds it on the active IDirect3DDevice9.
 * 
 * On first call, it lazily initializes the function-local static CD3DIndexBufferPool* s_pIndexPool (0x0076fb7c, guard flag bit 0 at 0x0076fb80) via GetD3DIndexBufferPool() (0x0063dbd0) inside an SEH frame. It clamps nQuadCount to a minimum of 0x4000 (16,384 quads) and computes the required byte size as nQuadCount * 12 (six 16-bit indices per quad).
 * 
 * If the global handle g_nQuadIndexBufferHandle (0x0075d108) is -1 or s_pIndexPool->GetBufferSize(handle) (0x0063d200) is less than nByteSize, it either allocates a new buffer via CreateBuffer(nByteSize, 0x40, 0x65, &handle, g_pD3DDevice) (0x0063dea0; 0x65 = D3DFMT_INDEX16, 0x40 = usage flags) or resizes it via ResizeBuffer(handle, nByteSize, g_pD3DDevice) (0x0063cef0). It then locks the buffer (0x0063e1b0), fills each quad i with two CCW/CW triangles (4i, 4i+1, 4i+2, 4i, 4i+2, 4i+3), and unlocks it (0x0063d620). Finally, it fetches the underlying IDirect3DIndexBuffer9* via GetD3DBuffer (0x0063cec0) and binds it through g_pD3DDevice (0x0076f4f8) virtual slot 104 (vtable+0x1a0, IDirect3DDevice9::SetIndices).
 */

#include "je_common.h"

struct IDirect3DIndexBuffer9;

struct IDirect3DDevice9Vtbl {
    void* m_slots[104];
    int32_t (__stdcall *SetIndices)(struct IDirect3DDevice9* pDevice, IDirect3DIndexBuffer9* pIndexData); // slot 104 = 0x1a0
};

struct IDirect3DDevice9 {
    IDirect3DDevice9Vtbl* lpVtbl;
};

class CD3DIndexBufferPool {
public:
    uint32_t GetBufferSize(int32_t nHandle);
    void CreateBuffer(uint32_t nByteSize, uint32_t nUsage, uint32_t nFormat, int32_t* pOutHandle, IDirect3DDevice9* pDevice);
    void ResizeBuffer(int32_t nHandle, uint32_t nByteSize, IDirect3DDevice9* pDevice);
    uint16_t* LockBuffer(int32_t nHandle, uint32_t nOffset, uint32_t nSize, uint32_t nFlags);
    void UnlockBuffer(int32_t nHandle);
    IDirect3DIndexBuffer9* GetD3DBuffer(int32_t nHandle);
};

extern CD3DIndexBufferPool* GetD3DIndexBufferPool();
extern int32_t g_nQuadIndexBufferHandle;
extern IDirect3DDevice9* g_pD3DDevice;

void BindQuadIndexBuffer(int32_t nQuadCount) {
    static CD3DIndexBufferPool* s_pIndexPool = GetD3DIndexBufferPool();

    if (nQuadCount <= 0x4000) {
        nQuadCount = 0x4000;
    }

    uint32_t nByteSize = nQuadCount * 12;
    if (g_nQuadIndexBufferHandle == -1 || s_pIndexPool->GetBufferSize(g_nQuadIndexBufferHandle) < nByteSize) {
        if (g_nQuadIndexBufferHandle == -1) {
            s_pIndexPool->CreateBuffer(nByteSize, 0x40, 0x65, &g_nQuadIndexBufferHandle, g_pD3DDevice);
        } else {
            s_pIndexPool->ResizeBuffer(g_nQuadIndexBufferHandle, nByteSize, g_pD3DDevice);
        }

        uint16_t* pIndices = s_pIndexPool->LockBuffer(g_nQuadIndexBufferHandle, 0, 0, 0);
        for (int32_t i = 0; i < nQuadCount; ++i) {
            *pIndices++ = (uint16_t)(i * 4);
            *pIndices++ = (uint16_t)(i * 4 + 1);
            *pIndices++ = (uint16_t)(i * 4 + 2);
            *pIndices++ = (uint16_t)(i * 4);
            *pIndices++ = (uint16_t)(i * 4 + 2);
            *pIndices++ = (uint16_t)(i * 4 + 3);
        }
        s_pIndexPool->UnlockBuffer(g_nQuadIndexBufferHandle);
    }

    IDirect3DIndexBuffer9* pIB = s_pIndexPool->GetD3DBuffer(g_nQuadIndexBufferHandle);
    g_pD3DDevice->lpVtbl->SetIndices(g_pD3DDevice, pIB);
}
