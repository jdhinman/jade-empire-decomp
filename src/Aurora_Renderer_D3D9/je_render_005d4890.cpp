// Function: je_render_005d4890
// Address:  0x005d4890 (387 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:02:15.773Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d4890
/*
 * Notes:
 * ResetD3D9DynamicBuffers tears down and recreates the Aurora D3D9 renderer's dynamic vertex buffer pools and scratch vertex buffers after a device reset. Parameters: none (__cdecl). It flushes device queues (0x5d2690(1)), releases cached shaders (0x5c8d00), destroys five global dynamic pools via DestroyPool (0x593ad0), and safely releases three COM IDirect3DVertexBuffer9 pointers (g_pVBStream0/1/2 at 0x76f750/54/58) via vtable +0x8. It then reinitializes the five pools via InitPool (0x593a50) with capacities -1, 0x10000, 4, 4, and 0x18, and allocates three dynamic write-only vertex buffers (usage 0x208, pool D3DPOOL_DEFAULT) of sizes 0xc000, 0xa000, and 0x30000 via IDirect3DDevice9::CreateVertexBuffer (+0x68), checking each HRESULT against .\aurdxcore.cpp lines 0x18a7, 0x18a9, and 0x18ab. If g_bHasExtraResources (0x76ea48) is set it calls RebuildExtraDeviceResources (0x5c9090), sets g_bBuffersInitialized (0x75ec0c) = 1, and tail-calls g_cRenderStateTracker.ResetAllStates (0x63ebd0).
 */

struct IDirect3DVertexBuffer9 {
    virtual int __stdcall QueryInterface(void* riid, void** ppvObj) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

struct IDirect3DDevice9 {
    virtual int __stdcall VFunc00() = 0; virtual int __stdcall VFunc04() = 0; virtual int __stdcall VFunc08() = 0; virtual int __stdcall VFunc0C() = 0;
    virtual int __stdcall VFunc10() = 0; virtual int __stdcall VFunc14() = 0; virtual int __stdcall VFunc18() = 0; virtual int __stdcall VFunc1C() = 0;
    virtual int __stdcall VFunc20() = 0; virtual int __stdcall VFunc24() = 0; virtual int __stdcall VFunc28() = 0; virtual int __stdcall VFunc2C() = 0;
    virtual int __stdcall VFunc30() = 0; virtual int __stdcall VFunc34() = 0; virtual int __stdcall VFunc38() = 0; virtual int __stdcall VFunc3C() = 0;
    virtual int __stdcall VFunc40() = 0; virtual int __stdcall VFunc44() = 0; virtual int __stdcall VFunc48() = 0; virtual int __stdcall VFunc4C() = 0;
    virtual int __stdcall VFunc50() = 0; virtual int __stdcall VFunc54() = 0; virtual int __stdcall VFunc58() = 0; virtual int __stdcall VFunc5C() = 0;
    virtual int __stdcall VFunc60() = 0; virtual int __stdcall VFunc64() = 0;
    virtual int __stdcall CreateVertexBuffer(unsigned int Length, unsigned long Usage, unsigned long FVF, int Pool, IDirect3DVertexBuffer9** ppVertexBuffer, void** pSharedHandle) = 0;
};

struct CDynamicBufferPool {
    int m_nDummy;
    void DestroyPool();
    void InitPool(int nCapacity);
};

struct CRenderStateTracker {
    int m_nDummy;
    void ResetAllStates();
};

void __cdecl FlushDeviceQueues(int bForce);
void __cdecl ReleaseCachedShaders();
void __cdecl CheckD3DResult(int hr, const char* pFile, int nLine);
void __cdecl RebuildExtraDeviceResources();

extern CDynamicBufferPool g_cPoolMain;
extern CDynamicBufferPool g_cPoolIndex;
extern CDynamicBufferPool g_cPoolQuad;
extern CDynamicBufferPool g_cPoolLine;
extern CDynamicBufferPool g_cPoolOverlay;
extern IDirect3DVertexBuffer9* g_pVBStream0;
extern IDirect3DVertexBuffer9* g_pVBStream1;
extern IDirect3DVertexBuffer9* g_pVBStream2;
extern IDirect3DDevice9* g_pD3DDevice;
extern unsigned char g_bHasExtraResources;
extern unsigned char g_bBuffersInitialized;
extern CRenderStateTracker g_cRenderStateTracker;

void __cdecl ResetD3D9DynamicBuffers() {
    FlushDeviceQueues(1);
    ReleaseCachedShaders();
    g_cPoolMain.DestroyPool();
    g_cPoolIndex.DestroyPool();
    g_cPoolQuad.DestroyPool();
    g_cPoolLine.DestroyPool();
    g_cPoolOverlay.DestroyPool();
    if (g_pVBStream0 != 0) {
        g_pVBStream0->Release();
        g_pVBStream0 = 0;
    }
    if (g_pVBStream1 != 0) {
        g_pVBStream1->Release();
        g_pVBStream1 = 0;
    }
    if (g_pVBStream2 != 0) {
        g_pVBStream2->Release();
        g_pVBStream2 = 0;
    }
    g_cPoolMain.InitPool(-1);
    g_cPoolIndex.InitPool(0x10000);
    g_cPoolQuad.InitPool(4);
    g_cPoolLine.InitPool(4);
    g_cPoolOverlay.InitPool(0x18);
    int hr;
    hr = g_pD3DDevice->CreateVertexBuffer(0xc000, 0x208, 0, 0, &g_pVBStream1, 0);
    CheckD3DResult(hr, ".\\aurdxcore.cpp", 0x18a7);
    hr = g_pD3DDevice->CreateVertexBuffer(0xa000, 0x208, 0, 0, &g_pVBStream2, 0);
    CheckD3DResult(hr, ".\\aurdxcore.cpp", 0x18a9);
    hr = g_pD3DDevice->CreateVertexBuffer(0x30000, 0x208, 0, 0, &g_pVBStream0, 0);
    CheckD3DResult(hr, ".\\aurdxcore.cpp", 0x18ab);
    if (g_bHasExtraResources != 0) {
        RebuildExtraDeviceResources();
    }
    g_bBuffersInitialized = 1;
    g_cRenderStateTracker.ResetAllStates();
}
