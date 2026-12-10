// Function: je_render_00593a50
// Address:  0x00593a50 (117 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:59:52.105Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00593a50
/*
 * Notes:
 * Subsystem: Immediate-Mode D3D9 Vertex Buffer Manager (Aurora_Renderer_D3D9.cpp / `.\Lti\ImmRender.cpp` line 0x4d).
 * Role: Releases any existing Direct3D9 dynamic vertex buffer and creates a fresh `D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY` (`0x208`) vertex buffer sized for `nVertexCount` vertices (defaulting `-1` to `2048` / `0x800`), resetting the write offset to zero.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`CImmVertexBuffer*` in `ecx`):
 *   - `+0x04`: `IDirect3DVertexBuffer9* m_pVertexBuffer` (COM interface; virtual `+0x08` = `Release()`).
 *   - `+0x08`: `int m_nCurrentOffset` (write offset reset to `0` after creation).
 *   - `+0x0c`: `int m_nVertexStride` (bytes per vertex, multiplied by `nVertexCount` to compute byte length).
 *   - `+0x14`: `int m_nMaxVertices` (stores effective vertex capacity).
 * - `nVertexCount`: requested vertex capacity, or `-1` to select the `0x800` (`2048`) default.
 * - Global `g_pD3D9Context` (`0x76ea40`): renderer singleton whose `IDirect3DDevice9* m_pDevice` sits at `+0x5e8` (virtual `+0x68` = `CreateVertexBuffer`).
 * 
 * Algorithm & Side Effects:
 * Fetches `pDevice = g_pD3D9Context ? g_pD3D9Context->m_pDevice : 0`. If `m_pVertexBuffer != 0`, invokes COM `Release()` and clears `m_pVertexBuffer = 0`. Substitutes `0x800` when `nVertexCount == -1`, saves `m_nMaxVertices = nVertexCount`, and calls `pDevice->CreateVertexBuffer(m_nVertexStride * nVertexCount, 0x208, 0, D3DPOOL_DEFAULT (0), &m_pVertexBuffer, 0)`. Passes the `HRESULT` to `CheckD3D9Result(hr, ".\\Lti\\ImmRender.cpp", 0x4d)` (`0x596e00`), then zeroes `m_nCurrentOffset`. Modders increasing UI/particle immediate-mode batch limits can raise the `0x800` default capacity or hook `ResizeBuffer` to detect device-reset buffer recreation.
 */

class IDirect3DVertexBuffer9 {
public:
    virtual void __stdcall QueryInterface();
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};

class IDirect3DDevice9 {
public:
    virtual void __stdcall V00();
    virtual void __stdcall V04();
    virtual void __stdcall V08();
    virtual void __stdcall V0c();
    virtual void __stdcall V10();
    virtual void __stdcall V14();
    virtual void __stdcall V18();
    virtual void __stdcall V1c();
    virtual void __stdcall V20();
    virtual void __stdcall V24();
    virtual void __stdcall V28();
    virtual void __stdcall V2c();
    virtual void __stdcall V30();
    virtual void __stdcall V34();
    virtual void __stdcall V38();
    virtual void __stdcall V3c();
    virtual void __stdcall V40();
    virtual void __stdcall V44();
    virtual void __stdcall V48();
    virtual void __stdcall V4c();
    virtual void __stdcall V50();
    virtual void __stdcall V54();
    virtual void __stdcall V58();
    virtual void __stdcall V5c();
    virtual void __stdcall V60();
    virtual void __stdcall V64();
    virtual long __stdcall CreateVertexBuffer(unsigned int Length, unsigned long Usage, unsigned long FVF,
                                              int Pool, IDirect3DVertexBuffer9** ppVertexBuffer, void* pSharedHandle);
};

struct CD3D9RenderContext {
    unsigned char m_pad00[0x5e8];
    IDirect3DDevice9* m_pDevice;      // +0x5e8
};

extern CD3D9RenderContext* g_pD3D9Context;
extern "C" void __cdecl CheckD3D9Result(long hr, const char* szFile, int nLine);

class CImmVertexBuffer {
public:
    unsigned char m_pad00[0x4];
    IDirect3DVertexBuffer9* m_pVertexBuffer; // +0x4
    int m_nCurrentOffset;                    // +0x8
    int m_nVertexStride;                     // +0xc
    int m_nField10;                          // +0x10
    int m_nMaxVertices;                      // +0x14

    void ResizeBuffer(int nVertexCount);
};

void CImmVertexBuffer::ResizeBuffer(int nVertexCount) {
    IDirect3DDevice9* pDevice = g_pD3D9Context ? g_pD3D9Context->m_pDevice : 0;
    if (m_pVertexBuffer != 0) {
        m_pVertexBuffer->Release();
        m_pVertexBuffer = 0;
    }
    if (nVertexCount == -1) {
        nVertexCount = 0x800;
    }
    m_nMaxVertices = nVertexCount;
    long hr = pDevice->CreateVertexBuffer(m_nVertexStride * nVertexCount, 0x208, 0, 0, &m_pVertexBuffer, 0);
    CheckD3D9Result(hr, ".\\Lti\\ImmRender.cpp", 0x4d);
    m_nCurrentOffset = 0;
}
