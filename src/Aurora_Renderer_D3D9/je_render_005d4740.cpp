// Function: je_render_005d4740
// Address:  0x005d4740 (321 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:07:30.799Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d4740
/*
 * Notes:
 * ReleaseD3D9DeviceResources (Aurora_Renderer_D3D9.cpp, 0x005D4740) tears down all D3DPOOL_DEFAULT Direct3D 9 surfaces, vertex declarations, render-target pairs, and auxiliary pools in response to a device-lost or renderer-reset notification.
 * 
 * Parameters (__cdecl):
 * - bDeviceLost (esp+0x4): non-zero initiates resource teardown; 0 returns immediately without changing state.
 * 
 * Algorithm and side effects:
 * 1. Guards on bDeviceLost != 0 and g_bDeviceResourcesReleased (0x0076F8B8) != true; sets g_bDeviceResourcesReleased = true to ensure idempotence.
 * 2. Releases dynamic buffers (0x00613080), shader caches (0x00628860), and main render targets (0x005D27A0) if g_pBackBufferTarget (0x0076F4F8) is non-null.
 * 3. Calls COM IUnknown::Release() (vtable +0x08, __stdcall) and clears four global D3D9 surface pointers: g_pDepthStencilSurface (0x0076F4FC), g_pShadowSurface (0x0076F71C), g_pPostProcessSurface (0x0076F614), and g_pBloomSurface (0x0076F718).
 * 4. Releases static renderer pools (0x005CA3E0).
 * 5. Iterates 0..g_nVertexDeclCount (0x0076FAC0), releasing each COM resource in g_ppVertexDecls (0x0076FABC) and freeing each metadata block in g_ppVertexDeclInfos (0x0076FAFC) via operator delete / free (0x006B2306), zeroing both slots.
 * 6. Iterates 0..g_nRenderTargetCount (0x0076FAE8), releasing m_pColorSurface (+0x00) and m_pDepthSurface (+0x04) on each non-null SRenderTargetEntry, freeing the entry, and clearing g_ppRenderTargets[j] (0x0076FAE4) unconditionally.
 * 7. Tail-calls NotifyDeviceLostComplete (0x00597600).
 * 
 * Codegen notes:
 * Loading g_ppVertexDecls[i] and g_ppVertexDeclInfos[i] into local pointers before null-checking reproduces MSVC 7.1's `mov eax, [eax+esi*4]; cmp eax, ebp` sequence and exact loop-alignment padding (`mov edi, edi`) before the second loop.
 */

struct ID3DResource {
    virtual int __stdcall QueryInterface(const void* riid, void** ppv);
    virtual uint32_t __stdcall AddRef();
    virtual uint32_t __stdcall Release(); // +0x08
};

struct SRenderTargetEntry {
    ID3DResource* m_pColorSurface; // 0x00
    ID3DResource* m_pDepthSurface; // 0x04
};

extern bool g_bDeviceResourcesReleased;
extern void* g_pBackBufferTarget;
extern ID3DResource* g_pDepthStencilSurface;
extern ID3DResource* g_pShadowSurface;
extern ID3DResource* g_pPostProcessSurface;
extern ID3DResource* g_pBloomSurface;

extern int g_nVertexDeclCount;
extern ID3DResource** g_ppVertexDecls;
extern void** g_ppVertexDeclInfos;

extern int g_nRenderTargetCount;
extern SRenderTargetEntry** g_ppRenderTargets;

extern void __cdecl ReleaseDynamicBuffers();
extern void __cdecl ReleaseShaderCaches();
extern void __cdecl ReleaseRenderTargets();
extern void __cdecl ReleaseStaticPools();
extern void __cdecl NotifyDeviceLostComplete();
extern void __cdecl FreeRenderMemory(void* pPtr);

void __cdecl ReleaseD3D9DeviceResources(int bDeviceLost)
{
    if (!bDeviceLost) {
        return;
    }
    if (g_bDeviceResourcesReleased == true) {
        return;
    }
    g_bDeviceResourcesReleased = true;

    ReleaseDynamicBuffers();
    ReleaseShaderCaches();

    if (g_pBackBufferTarget != 0) {
        ReleaseRenderTargets();
    }
    if (g_pDepthStencilSurface != 0) {
        g_pDepthStencilSurface->Release();
        g_pDepthStencilSurface = 0;
    }
    if (g_pShadowSurface != 0) {
        g_pShadowSurface->Release();
        g_pShadowSurface = 0;
    }
    if (g_pPostProcessSurface != 0) {
        g_pPostProcessSurface->Release();
        g_pPostProcessSurface = 0;
    }
    if (g_pBloomSurface != 0) {
        g_pBloomSurface->Release();
        g_pBloomSurface = 0;
    }

    ReleaseStaticPools();

    for (int i = 0; i < g_nVertexDeclCount; ++i) {
        ID3DResource* pDecl = g_ppVertexDecls[i];
        if (pDecl != 0) {
            pDecl->Release();
            g_ppVertexDecls[i] = 0;
        }
        void* pInfo = g_ppVertexDeclInfos[i];
        if (pInfo != 0) {
            FreeRenderMemory(pInfo);
            g_ppVertexDeclInfos[i] = 0;
        }
    }

    for (int j = 0; j < g_nRenderTargetCount; ++j) {
        SRenderTargetEntry* pEntry = g_ppRenderTargets[j];
        if (pEntry != 0) {
            if (pEntry->m_pColorSurface != 0) {
                pEntry->m_pColorSurface->Release();
                pEntry->m_pColorSurface = 0;
            }
            if (pEntry->m_pDepthSurface != 0) {
                pEntry->m_pDepthSurface->Release();
                pEntry->m_pDepthSurface = 0;
            }
            FreeRenderMemory(pEntry);
        }
        g_ppRenderTargets[j] = 0;
    }

    NotifyDeviceLostComplete();
}
